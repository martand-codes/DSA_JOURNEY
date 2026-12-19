/*
------------------------------------------------------------
Problem : 752. Open the Lock
Pattern : Breadth-First Search (BFS)
          + Graph Traversal + State Space Search
          + Hash Set

Time Complexity :
O(10^4 + D)

- There are at most 10^4 possible lock combinations
  (0000 to 9999).
- Each combination has exactly 8 possible neighboring
  states: 4 wheels, each rotatable in 2 directions.
- Every state is visited at most once.
- Checking deadends and visited states takes O(1)
  average time using unordered_set.
- D = Number of deadend combinations inserted into
  the deadends hash set.

Overall: O(10^4 + D)

Space Complexity :
O(10^4 + D)

- dead stores all forbidden combinations.
- visited stores combinations already explored.
- The BFS queue can contain up to O(10^4) states.

Idea:
1. Convert the deadends vector into an unordered_set
   for efficient lookup.

2. Check whether the initial combination "0000" is
   a deadend.
   - If it is forbidden, return -1 immediately.

3. Initialize BFS:
   - Start from "0000".
   - Store each state along with the number of turns
     required to reach it.
   - Insert "0000" into visited.

4. Process states level by level using a queue.

5. For every extracted state:
   - Retrieve the current lock combination.
   - Retrieve the number of turns taken.
   - If the current combination matches target,
     return the number of turns.

6. Generate all possible neighboring combinations:
   - Iterate through the four wheel positions.
   - For each wheel, try rotating it in two directions:
       a. One step backward (-1).
       b. One step forward (+1).

7. Calculate the rotated digit using:

   digit = (digit + rotation + 10) % 10

   This handles circular rotation:
   - 0 rotated backward becomes 9.
   - 9 rotated forward becomes 0.

8. For every generated combination:
   - Check that it is not a deadend.
   - Check that it has not already been visited.
   - If both conditions are satisfied:
       a. Mark it visited.
       b. Push it into the queue with turns + 1.

9. Continue BFS until the target is found or the queue
   becomes empty.

10. If the queue becomes empty, return -1 because no
    valid sequence of rotations can reach the target.

Key Insight:
- Every lock combination represents a node in an
  unweighted graph.
- Each valid single-wheel rotation represents an edge.
- Since every rotation costs exactly one turn, BFS
  guarantees the shortest path from "0000" to target.
- The visited set prevents revisiting states and avoids
  infinite cycles.
- Marking a state visited when inserting it into the
  queue ensures that each state is enqueued at most once.

Important Concepts:
- State Space Search: Each four-digit combination is
  treated as a unique state.
- BFS: Finds the minimum number of moves in an
  unweighted graph.
- Circular Rotation: Modulo 10 handles wraparound
  between digits 0 and 9.
- unordered_set: Provides average O(1) membership checks.
- Deadend Filtering: Forbidden states are never explored.

Edge Cases:
- Starting combination is a deadend: return -1.
- Target is "0000": return 0, provided the starting
  combination is not forbidden.
- Target is unreachable: return -1.

Complexity Variables:
- Maximum states = 10^4.
- D = Number of deadend combinations.
- Each state has at most 8 possible transitions.

------------------------------------------------------------
*/

class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        unordered_set<string> dead(deadends.begin(), deadends.end()); 
        if(dead.count("0000")) {
            return -1;
        }
        // BFS
        queue<pair<string, int>> Q;
        unordered_set<string> visited; // Visited Vectorish
        Q.push({"0000", 0});
        visited.insert("0000"); // Src == Visisted

        while(!Q.empty()) {
            pair<string, int> current = Q.front();
            Q.pop();

            string code = current.first;
            int turns = current.second;

            if(code == target) {
                return turns;
            }

            // Traversing
            for(int i = 0; i < 4; i++) {
                int rotation[2] = {-1, 1};
                for(int r = 0; r < 2; r++) {
                    string updatedCode = code;

                    int digit = updatedCode[i] - '0';
                    digit = (digit + rotation[r] + 10) % 10;
                    updatedCode[i] = digit + '0';

                    if(!dead.count(updatedCode) && !visited.count(updatedCode)) {
                        visited.insert(updatedCode);
                        Q.push({updatedCode, turns + 1});
                    }
                }
            }
        }
        return -1;
    }
};