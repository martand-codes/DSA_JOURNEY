/*
------------------------------------------------------------
Problem : Cheapest Flights Within K Stops (LeetCode 787)
Pattern : Graphs / Bellman-Ford Algorithm / Dynamic Programming /
          Bounded Shortest Path / Relaxation

Time Complexity :
O((K + 1) * E)

- K = Maximum number of allowed stops.
- E = Number of flights (directed edges).
- The algorithm performs K + 1 iterations.
- Each iteration traverses all E flights.
- Therefore, the total time complexity is O((K + 1) * E).

Space Complexity :
O(V)

- dist array requires O(V) space.
- tempDist creates an additional O(V) array.
- No adjacency list or priority queue is required.
- Overall auxiliary space complexity is O(V).

Idea:
1. Initialize a distance array to store the minimum cost
   required to reach every city from the source.

       vector<int> dist(n, INT_MAX);

   INT_MAX represents that a city is currently unreachable.

2. Set the source city's cost to zero:

       dist[src] = 0;

3. Perform exactly K + 1 iterations of edge relaxation.

   Why K + 1?
   - A path with 0 stops contains at most 1 flight.
   - A path with 1 stop contains at most 2 flights.
   - A path with K stops contains at most K + 1 flights.

4. At the beginning of every iteration, create a temporary
   distance array:

       vector<int> tempDist = dist;

   This preserves the distances calculated using the previous
   iteration.

5. Traverse every flight.

   For each flight:

       u = Source city
       v = Destination city
       w = Flight cost

6. Check whether the source city is reachable:

       if (dist[u] != INT_MAX)

   This prevents performing arithmetic on the unreachable
   distance marker.

7. Calculate the cost of reaching v through u:

       dist[u] + w

8. If this cost is smaller than the currently stored
   temporary distance of v, update it:

       tempDist[v] = dist[u] + w;

9. After processing all flights, update the distance array:

       dist = tempDist;

   This makes the newly calculated distances available
   for the next iteration.

10. After K + 1 iterations:

    - If dist[dst] == INT_MAX, the destination cannot be
      reached within the allowed number of flights.
      Return -1.
    - Otherwise, return dist[dst] as the minimum cost.

Key Insight:
The central idea is to limit the number of edges used
in the shortest path.

A normal shortest-path algorithm may find a cheaper route
that uses more than K stops, which would violate the
problem constraint.

This solution uses a Bellman-Ford-style relaxation approach
to restrict paths to at most K + 1 flights.

Why Use tempDist?
This is the most important part of the implementation.

The current iteration must use only distances calculated
in the previous iteration.

If we directly updated dist while traversing flights,
multiple edges could be relaxed in the same iteration,
potentially allowing a path containing more than one
additional flight.

By maintaining two arrays:

    dist      = Results from the previous iteration.
    tempDist  = Results for the current iteration.

We ensure that every iteration extends paths by at most
one additional flight.

DP Interpretation:
Let:

    dp[i][v] = Minimum cost to reach city v using
               at most i flights.

The transition is:

    dp[i][v] = min(
        dp[i][v],
        dp[i - 1][u] + w
    )

The implementation optimizes this DP using two
one-dimensional arrays instead of maintaining a full
two-dimensional DP table.

Important Graph Concepts:
- Bellman-Ford: Repeatedly relaxes graph edges to calculate
  shortest paths.
- Bounded Shortest Path: Finds the cheapest path subject
  to a maximum number of edges.
- Dynamic Programming: Builds solutions using results
  from the previous iteration.
- Edge Relaxation: Updates a destination's minimum cost
  when a cheaper route is discovered.
- Snapshot Array: Prevents multiple-edge updates within
  the same iteration.

Complexity Variables:
V = Number of cities (n).
E = Number of flights.
K = Maximum number of allowed stops.
K + 1 = Maximum number of flights permitted.

Important Assumption:
Flight costs are non-negative and fit within the integer
range under the problem constraints.

------------------------------------------------------------
*/

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        for (int i = 0; i <= k; i++) {
            vector<int> tempDist = dist;
            for (int j = 0; j < flights.size(); j++) {
                int u = flights[j][0];
                int v = flights[j][1];
                int w = flights[j][2];
                if (dist[u] != INT_MAX) {
                    if (dist[u] + w < tempDist[v]) {
                        tempDist[v] = dist[u] + w;
                    }
                }
            }
            dist = tempDist;
        }
        if (dist[dst] == INT_MAX) {
            return -1;
        }
        return dist[dst];
    }
};