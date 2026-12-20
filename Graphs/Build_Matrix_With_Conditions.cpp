/*
------------------------------------------------------------
Problem : 2392. Build a Matrix With Conditions
Pattern : Topological Sorting - Kahn's Algorithm
          + BFS + Directed Acyclic Graph (DAG)
          + Matrix Construction

Time Complexity :
O(K^2 + E1 + E2)

- K = Number of elements (1 to K).
- E1 = Number of row conditions.
- E2 = Number of column conditions.

1. Row Topological Sort:
   O(K + E1)

2. Column Topological Sort:
   O(K + E2)

3. Building rowPos[] and colPos[]:
   O(K)

4. Initializing the K x K matrix:
   O(K^2)

5. Placing all K elements into the matrix:
   O(K)

Overall: O(K^2 + E1 + E2)

Space Complexity :
O(K^2 + E1 + E2)

- Matrix requires O(K^2) space.
- Each adjacency list requires O(K + E) space.
- rowPos[] and colPos[] require O(K) space each.
- BFS queues and topological ordering vectors require O(K).

Idea:
1. The problem requires constructing a K x K matrix
   containing every number from 1 to K exactly once.

2. Two independent ordering constraints must be satisfied:
   - Row conditions determine the relative row positions.
   - Column conditions determine the relative column positions.

3. Perform Topological Sorting independently for both
   sets of conditions using the helper function kahn().

4. Row Ordering:
   - Call kahn(k, rowConditions).
   - Obtain a valid topological ordering of all K numbers.
   - rowOrder[i] represents the number placed at row i.

5. Column Ordering:
   - Call kahn(k, colConditions).
   - Obtain a valid topological ordering of all K numbers.
   - colOrder[i] represents the number placed at column i.

6. Check whether either topological ordering is invalid:
   - If rowOrder or colOrder is empty, a cycle exists
     in at least one constraint graph.
   - Return an empty matrix because no valid arrangement
     is possible.

7. Build position lookup arrays:
   - rowPos[num] stores the row index assigned to num.
   - colPos[num] stores the column index assigned to num.

   Iterate through both topological orderings and record
   the corresponding positions.

8. Initialize a K x K matrix with zeros.

9. Place every number from 1 to K:
   - Find its assigned row using rowPos[num].
   - Find its assigned column using colPos[num].
   - Place the number at:

     matrix[rowPos[num]][colPos[num]] = num

10. Return the completed matrix.

KAHN() HELPER FUNCTION:

1. Construct a directed graph using an adjacency list.

   For every condition [u, v]:

   Add edge:
   u -> v

   This means u must appear before v.

2. Calculate the indegree of every node.

3. Insert all nodes with indegree 0 into the BFS queue.

4. Perform BFS:
   - Extract a node u and append it to answer.
   - Traverse all outgoing neighbors v.
   - Decrease indegree[v].
   - If indegree[v] becomes 0, push v into the queue.

5. After BFS:
   - If answer.size() != K, a cycle exists.
   - Return an empty vector.
   - Otherwise, return the valid topological ordering.

Key Insight:
- Row and column constraints are independent.
- Instead of trying to construct the matrix directly,
  calculate a valid topological ordering for each dimension.
- Position arrays allow O(1) lookup of the row and column
  assigned to every number.
- Combining the two independent positions gives the
  final matrix placement.
- If either constraint graph contains a cycle, a valid
  matrix cannot be constructed.

Important Concepts:
- Kahn's Algorithm: Generates a topological ordering
  using BFS and indegree tracking.
- Cycle Detection: If fewer than K nodes are processed,
  the directed graph contains a cycle.
- Independent Topological Sorts: Row and column conditions
  are processed separately.
- Position Mapping: Converts ordering vectors into
  direct index lookups.
- Matrix Construction: Each number receives exactly one
  row and one column position.

Complexity Variables:
- K = Number of elements and matrix dimensions.
- E1 = Number of row conditions.
- E2 = Number of column conditions.

------------------------------------------------------------
*/

class Solution {
public:
    
    vector<vector<int>> buildMatrix(int k, vector<vector<int>>& rowConditions, vector<vector<int>>& colConditions) {
        vector<int> rowOrder = kahn(k, rowConditions);
        vector<int> colOrder = kahn(k, colConditions);

        if (rowOrder.empty() || colOrder.empty()) {
            return {};
        }
        vector<int> rowPos(k + 1, 0);
        vector<int> colPos(k + 1, 0);

        for (int i = 0; i < k; i++) {
            rowPos[rowOrder[i]] = i;
            colPos[colOrder[i]] = i;
        }

        // 4. Fill the k x k matrix
        vector<vector<int>> matrix(k, vector<int>(k, 0));
        for (int num = 1; num <= k; num++) {
            int r = rowPos[num];
            int c = colPos[num];
            matrix[r][c] = num;
        }

        return matrix;
    }
    // Helper Function
    vector<int> kahn(int k, vector<vector<int>>& conditions) {
        vector<vector<int>> adj(k + 1);
        vector<int> degrees(k + 1, 0);

        for(int i = 0; i < conditions.size(); i++) {
            int u = conditions[i][0];
            int v = conditions[i][1];

            adj[u].push_back(v);
            degrees[v]++;
        }
        queue<int> Q;
        for(int i = 1; i <= k; i++) {
            if(degrees[i] == 0) {
                Q.push(i);
            }
        }

        vector<int> answer;
        while(!Q.empty()) {
            int u = Q.front();
            Q.pop();
            answer.push_back(u);

            for(int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                degrees[v]--;

                if(degrees[v] == 0) {
                    Q.push(v);
                }
            }
        }
        if(answer.size() != k) {
            return {};
        }
        return answer;
    }
};