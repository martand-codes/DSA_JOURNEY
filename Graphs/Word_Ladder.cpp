/*
------------------------------------------------------------
Problem : 127. Word Ladder
Pattern : Breadth-First Search (BFS)
          + Graph Traversal + Implicit Graph
          + Hash Set

Time Complexity :
O(N * L * 26 * L)

- N = Number of words in wordList.
- L = Length of each word.
- Each word is processed at most once because it is
  removed from pool when discovered.
- For every processed word:
    1. Iterate through all L character positions.
    2. Try all 26 lowercase English letters.
    3. Constructing each nextWord takes O(L) time.
    4. Hash set lookup and deletion take O(L) average
       time because the key is a string.

Overall: O(N * 26 * L^2), commonly expressed as O(N * L^2)
when the alphabet size is treated as constant.

Space Complexity :
O(N * L)

- pool stores the remaining unvisited dictionary words.
- BFS queue can contain up to O(N) words.
- Each stored word requires O(L) space.

Idea:
1. Convert wordList into an unordered_set called pool.
   - This allows efficient lookup of valid dictionary words.
   - It also helps prevent duplicate processing.

2. Check whether endWord exists in pool.
   - If it does not exist, return 0 because the
     transformation is impossible.

3. Initialize BFS:
   - Start from beginWord.
   - Set the initial sequence length to 1 because
     beginWord itself counts as a word in the sequence.
   - Push {beginWord, 1} into the queue.

4. Process words using BFS:
   - Extract the current word and its sequence length.
   - If the current word equals endWord, return the
     current sequence length.

5. Generate all possible one-character transformations:
   - Iterate through every character position in the word.
   - Try replacing the current character with every
     lowercase English letter from 'a' to 'z'.
   - Construct the resulting nextWord.

6. Check whether nextWord exists in pool:
   - If it exists, it is a valid unvisited transformation.
   - Remove it from pool immediately to mark it visited.
   - Push {nextWord, sequence + 1} into the BFS queue.

7. Continue until endWord is found or the queue becomes
   empty.

8. If the queue becomes empty, return 0 because no valid
   transformation sequence exists.

Key Insight:
- Every word represents a node in an implicit graph.
- Two words are connected if they differ by exactly
  one character.
- BFS finds the shortest transformation sequence because
  every valid transformation has an equal cost of one.
- Instead of explicitly constructing the graph, generate
  neighboring words dynamically by changing one character.
- Removing a discovered word from pool acts as the visited
  mechanism and ensures that each word is processed once.

Important Concepts:
- Implicit Graph: Neighbors are generated dynamically
  rather than stored in an adjacency list.
- BFS: Guarantees the shortest transformation sequence
  in an unweighted graph.
- Hash Set: Provides efficient dictionary membership checks.
- Visited Optimization: Erasing a word immediately after
  discovery prevents duplicate queue insertions.
- Sequence Counting: Starts at 1 because both beginWord
  and endWord are included in the transformation sequence.

Edge Cases:
- endWord is not present in wordList: return 0.
- beginWord == endWord and endWord exists in wordList:
  return 1.
- No valid transformation path exists: return 0.

Complexity Variables:
- N = Number of words in wordList.
- L = Length of each word.
- 26 = Number of lowercase English letters.

------------------------------------------------------------
*/


class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> pool(wordList.begin(), wordList.end());

        if(!pool.count(endWord)) {
            return 0;
        }
        // BFS
        queue<pair<string, int>> Q;
        Q.push({beginWord, 1});

        while(!Q.empty()) {
            pair<string, int> current = Q.front();
            Q.pop();

            string word = current.first;
            int sequence = current.second;

            if(word == endWord) {
                return sequence;
            }
            for(int i = 0; i < word.size(); i++) {
                for(char ch = 'a'; ch <= 'z'; ch++) {
                    string nextWord = word;
                    nextWord[i] = ch;

                    if(pool.count(nextWord)) {
                        pool.erase(nextWord);
                        Q.push({nextWord, sequence + 1});
                    }
                }
            }
        }
        return 0;
    }
};