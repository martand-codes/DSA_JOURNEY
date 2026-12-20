/*
------------------------------------------------------------
Problem : 269. Alien Dictionary
Pattern : Topological Sorting - Kahn's Algorithm
          + BFS + Directed Acyclic Graph (DAG)
          + String Processing

Time Complexity :
O(C + V + E)

- C = Total number of characters across all words.
- V = Number of unique characters (at most 26).
- E = Number of ordering relationships between characters.

1. Identifying unique characters:
   O(C)

2. Building the adjacency list:
   - Compare every pair of adjacent words.
   - Each comparison examines at most the length of
     the shorter word.
   - Overall: O(C)

3. Initializing the BFS queue:
   O(26)

4. Kahn's BFS:
   O(V + E)

5. Cycle detection and result validation:
   O(V)

Overall: O(C + V + E)

Space Complexity :
O(V + E)

- present[] stores which characters exist.
- adj[] stores character ordering relationships.
- indegree[] stores incoming edge counts.
- BFS queue and resulting string require O(V) space.

Since the alphabet contains only 26 lowercase letters,
the auxiliary graph space is bounded by a constant
for this implementation.

Idea:
1. Identify all unique characters appearing in words.

   - Use present[26] to track whether a character exists.
   - Convert each character into an integer index using:

     ch - 'a'

   - Maintain totalChars to count the number of unique
     characters.

2. Build the directed graph by comparing adjacent words.

   - Only adjacent words need to be compared because
     the dictionary is already sorted according to
     the alien language's ordering.

3. For every adjacent pair (w1, w2):
   - Find the minimum length of both words.
   - Compare characters from left to right.
   - Stop at the FIRST differing character.

4. When a differing character is found:

   u = w1[j] - 'a'
   v = w2[j] - 'a'

   Add the directed edge:

   u -> v

   This means character u comes before character v
   in the alien alphabet.

   Increment indegree[v].

5. Why only the first differing character?
   - The first mismatch determines the ordering relationship.
   - Characters after that mismatch provide no additional
     valid ordering information from this word pair.

6. Handle the Prefix Trap:

   Example:
   w1 = "abc"
   w2 = "ab"

   If no differing character is found within the shorter
   word and w1 is longer than w2, the dictionary ordering
   is invalid.

   Return an empty string.

7. Initialize Kahn's BFS:
   - Iterate through all 26 characters.
   - Insert only PRESENT characters with indegree 0
     into the queue.
   - Characters that do not appear in the input must
     not be included in the final ordering.

8. Perform BFS:
   - Extract a character u.
   - Append it to the result string.
   - Traverse all outgoing neighbors v.
   - Decrease indegree[v].
   - If indegree[v] becomes 0, push v into the queue.

9. Perform cycle detection:
   - Compare the number of characters in the resulting
     string with totalChars.
   - If they differ, a cycle exists in the ordering
     constraints.
   - Return an empty string.

10. If all unique characters are processed, return
    the valid alien alphabet ordering.

Key Insight:
- The alien dictionary problem can be converted into
  a directed graph of character dependencies.
- Every directed edge u -> v represents that u must
  appear before v.
- Topological sorting produces a valid ordering that
  satisfies all discovered relationships.
- Only characters present in the input are included.
- A cycle means contradictory ordering constraints,
  making a valid alphabet impossible.

Important Concepts:
- Topological Sorting: Determines a valid ordering
  of characters based on dependencies.
- Kahn's Algorithm: Uses indegree and BFS to construct
  the ordering.
- First Mismatch Rule: Only the first differing
  character between adjacent words establishes an edge.
- Prefix Validation: A longer word cannot appear before
  its exact shorter prefix.
- Cycle Detection: If not all unique characters are
  processed, the graph contains a cycle.
- Character Mapping: Converts lowercase letters into
  indices from 0 to 25.

Important Implementation Note:
- Your implementation may add duplicate directed edges
  if the same ordering relationship appears in multiple
  adjacent word comparisons.
- This does not make the result incorrect because each
  duplicate edge increments indegree and is also
  decremented separately during BFS.
- However, duplicate edges can be avoided using a set
  if desired.

Complexity Variables:
- C = Total number of characters across all input words.
- V = Number of unique characters.
- E = Number of directed ordering relationships.

------------------------------------------------------------
*/

class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        // 1. Track which of the 26 letters actually appear in the input
        vector<bool> present(26, false);
        int totalChars = 0;

        for (int i = 0; i < words.size(); i++) {
            for (int j = 0; j < words[i].size(); j++) {
                int ch = words[i][j] - 'a';
                if (!present[ch]) {
                    present[ch] = true;
                    totalChars++;
                }
            }
        }

        // 2. Build the Adjacency List and Indegree array by comparing adjacent words
        vector<vector<int>> adj(26);
        vector<int> indegree(26, 0);

        for (int i = 0; i < words.size() - 1; i++) {
            string w1 = words[i];
            string w2 = words[i + 1];

            int minLen = min(w1.size(), w2.size());
            bool foundDiff = false;

            for (int j = 0; j < minLen; j++) {
                if (w1[j] != w2[j]) {
                    int u = w1[j] - 'a';
                    int v = w2[j] - 'a';

                    adj[u].push_back(v);
                    indegree[v]++;
                    foundDiff = true;
                    break; // ONLY the first differing character gives a valid rule!
                }
            }

            // Prefix Trap: e.g., w1 = "abc", w2 = "ab" -> invalid dictionary order
            if (!foundDiff && w1.size() > w2.size()) {
                return "";
            }
        }

        // 3. Push all PRESENT letters with 0 indegree into the BFS Queue
        queue<int> Q;
        for (int i = 0; i < 26; i++) {
            if (present[i] && indegree[i] == 0) {
                Q.push(i);
            }
        }

        // 4. Standard Kahn's BFS Loop
        string order = "";
        while (!Q.empty()) {
            int u = Q.front();
            Q.pop();
            order.push_back(u + 'a'); // Convert 0..25 back to 'a'..'z'

            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                indegree[v]--;

                if (indegree[v] == 0) {
                    Q.push(v);
                }
            }
        }

        // 5. Cycle Check: Did we place every unique letter?
        if (order.size() != totalChars) {
            return "";
        }
        return order;
    }
};