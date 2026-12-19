/*
------------------------------------------------------------
Problem : 778. Swim in Rising Water
Pattern : Modified Dijkstra's Algorithm
          + Min Heap + Grid Traversal
          + Minimax Path

Time Complexity :
O(N^2 * log(N^2))
= O(N^2 * log N)

- N = Number of rows and columns in the square grid.
- Each cell represents a vertex in the graph.
- Every cell has at most 4 neighboring cells.
- The priority queue processes cell updates using
  logarithmic heap operations.
- At most O(N^2) cells and O(N^2) edge relaxations
  are involved.

Space Complexity :
O(N^2)

- distance[][] stores the minimum time required to reach
  each cell.
- The priority queue can contain O(N^2) entries in the
  standard complexity analysis.
- Direction arrays use O(1) auxiliary space.

Idea:
1. Treat the grid as a weighted graph:
   - Each cell represents a vertex.
   - Each cell is connected to its four adjacent cells.
   - The value grid[r][c] represents the elevation of
     that cell.

2. Initialize distance[][] with INT_MAX.
   - distance[r][c] represents the minimum possible time
     required to reach cell (r, c).
   - Set distance[0][0] = grid[0][0], since the starting
     cell's elevation determines the earliest possible
     time at which we can enter it.

3. Insert the starting cell into a min heap:
   {grid[0][0], {0, 0}}

4. Extract the cell with the smallest currently known
   required time from the priority queue.

5. If the extracted cell is the destination (n-1, n-1),
   return the current time.
   - Dijkstra guarantees that the first non-stale
     destination extracted has the optimal answer.

6. Skip outdated heap entries:
   - If time > distance[r][c], ignore the entry because
     a better path has already been discovered.

7. Explore all four neighboring cells:
   - Check whether the neighboring coordinates are valid.
   - Calculate the minimum time required to enter the
     neighboring cell:

     newTime = max(time, grid[nr][nc])

8. Perform relaxation:
   - If newTime is smaller than distance[nr][nc]:
       a. Update distance[nr][nc].
       b. Push the updated state into the min heap.

9. Continue until the destination is reached.

Key Insight:
- The water level must be at least the elevation of every
  cell visited along the path.
- Therefore, the time required for a path is determined
  by its maximum elevation, not the sum of elevations.
- The transition is:

  newTime = max(currentTime, grid[nr][nc])

- The objective is to find a path that minimizes the
  maximum elevation encountered along that path.
- This is a Minimax Path problem, solved using a modified
  Dijkstra's algorithm.

Important Concepts:
- Modified Dijkstra: Uses max() instead of addition
  when calculating the next path cost.
- Min Heap: Processes cells with the smallest required
  water level first.
- Relaxation: Updates a cell only when a path requiring
  less time is discovered.
- Stale Entry Check: Prevents processing outdated states.
- Early Termination: Returning when the destination is
  extracted is valid due to Dijkstra's greedy property.

Difference from Path With Minimum Effort (LC 1631):
- LC 1631: Edge cost is the absolute height difference
  between adjacent cells.
- LC 778: Cost of entering a cell is its elevation.
- Both use the same minimax transition:

  newCost = max(currentCost, nextCost)

Complexity Variables:
- N = Number of rows and columns.
- V = N^2 cells.
- E = O(4 * N^2) neighboring connections.

------------------------------------------------------------
*/

class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();

        vector<vector<int>> distance(n, vector<int>(n, INT_MAX));
        distance[0][0] = grid[0][0];

        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;

        pq.push({grid[0][0], {0, 0}}); // {Time, {row, column}}

        // Up Down Left Right
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0 , -1, 1};

        while(!pq.empty()) {
            pair<int, pair<int, int>> current = pq.top();
            pq.pop();

            int time = current.first;
            int r = current.second.first;
            int c = current.second.second;

            if(r == n - 1 && c == n -1) {
                return time;
            }

            // Skipping Outdated Values
            if(time > distance[r][c]) {
                continue;
            }

            for(int i = 0; i < 4; i++) {
                int nr = r + dr[i];
                int nc = c + dc[i];

                // Boundary Check
                if(nr >= 0 && nr < n && nc >= 0 && nc < n) {
                    int newTime = max(time, grid[nr][nc]);

                    // Main Relaxation
                    if(newTime < distance[nr][nc]) {
                        distance[nr][nc] = newTime;
                        pq.push({newTime, {nr, nc}});
                    }
                }
            }
        }
        return 0;

    }
};