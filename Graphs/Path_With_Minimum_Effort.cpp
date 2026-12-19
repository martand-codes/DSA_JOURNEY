/*
------------------------------------------------------------
Problem : 1631. Path With Minimum Effort
Pattern : Modified Dijkstra's Algorithm
          + Min Heap + Grid Traversal
          + Minimax Path

Time Complexity :
O(N * M * log(N * M))

- N = Number of rows.
- M = Number of columns.
- Each cell represents a vertex in the graph.
- Each cell has at most 4 neighboring vertices.
- The priority queue processes distance updates using
  logarithmic heap operations.
- Therefore, the overall complexity is
  O(N * M * log(N * M)).

Space Complexity :
O(N * M)

- distance[][] stores the minimum effort required to reach
  each cell.
- The priority queue can contain O(N * M) entries in the
  standard complexity analysis.
- Direction arrays use O(1) auxiliary space.

Idea:
1. Treat the height matrix as a weighted graph:
   - Every cell represents a vertex.
   - Each cell is connected to its four adjacent cells.
   - The edge weight is the absolute height difference
     between two adjacent cells.

2. Initialize distance[][] with INT_MAX.
   - distance[r][c] represents the minimum possible
     effort required to reach cell (r, c).
   - Set distance[0][0] = 0 because the starting cell
     requires no effort to reach.

3. Use a min heap to process cells in increasing order
   of their current minimum effort.
   - Each entry stores {effort, {row, column}}.

4. Extract the cell with the minimum effort from the heap.

5. If the extracted cell is the destination (rows-1, columns-1),
   return its effort.
   - Dijkstra guarantees that the first non-stale
     destination extracted has the optimal effort.

6. Skip stale heap entries:
   - If the extracted effort is greater than distance[r][c],
     ignore it because a better path has already been found.

7. Explore all four neighboring cells:
   - Check whether the neighboring coordinates are valid.
   - Calculate the height difference:

     jump = abs(heights[nr][nc] - heights[r][c])

   - Calculate the effort of reaching the neighbor:

     newEffort = max(effort, jump)

8. Relax the neighboring cell:
   - If newEffort is smaller than its currently stored
     distance, update distance and push the new state
     into the priority queue.

9. Continue until the destination is reached.

Key Insight:
- Unlike standard Dijkstra, where path costs are added,
  this problem minimizes the maximum edge weight along
  the entire path.
- Therefore, the transition is:

  newEffort = max(currentEffort, edgeWeight)

- The goal is to find a path whose largest height difference
  between any two consecutive cells is as small as possible.
- The min heap ensures that the path with the smallest
  currently known effort is processed first.

Important Concepts:
- Modified Dijkstra: Uses max() instead of addition when
  calculating the next path cost.
- Min Heap: Prioritizes cells with the smallest effort.
- Relaxation: Updates a cell only when a better effort
  is discovered.
- Stale Entry Check: Avoids processing outdated heap entries.
- Early Termination: Returning when the destination is
  extracted is valid because of Dijkstra's greedy property.

Complexity Variables:
- N = Number of rows.
- M = Number of columns.
- V = N * M cells.
- E = O(4 * N * M) neighboring connections.

------------------------------------------------------------
*/

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = heights.size();
        int columns = heights[0].size();

        vector<vector<int>> distance(rows, vector<int>(columns, INT_MAX));

        distance[0][0] = 0;

        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;

        pq.push({0, {0,0}}); //({effort, {rows, columns}})

        // {Up, Down, Left, Right}
        int directedRows[4] = {-1, 1, 0, 0};
        int directedColumns[4] = {0, 0, -1, 1};

        while(!pq.empty()) {
            pair<int, pair<int, int>> current = pq.top();
            pq.pop();

            int effort = current.first;
            int r = current.second.first;
            int c = current.second.second;

            if(r == rows - 1 && c == columns - 1) {
                return effort;
            }

            if(effort > distance[r][c]) {
                continue;
            }

            for(int i = 0; i < 4; i++) {
                int neighbourRow = r + directedRows[i];
                int neighbourColumn = c + directedColumns[i];

                // Boundary Check
                if(neighbourRow >= 0 && neighbourRow < rows && neighbourColumn >= 0 && neighbourColumn < columns) {
                    int jump = abs(heights[neighbourRow][neighbourColumn] - heights[r][c]);

                    int newEffort = max(effort, jump);

                    if(newEffort < distance[neighbourRow][neighbourColumn]) {
                        distance[neighbourRow][neighbourColumn] = newEffort;
                        pq.push({newEffort, {neighbourRow, neighbourColumn}});
                    }
                }
            }
        }
        return 0; 
    }
};