/*
------------------------------------------------------------
Problem : 1584. Min Cost to Connect All Points
Pattern : Minimum Spanning Tree (MST) - Prim's Algorithm
          Greedy + Min Heap + Graph

Time Complexity :
O(N^2 log N)

- Each point is added to the MST exactly once.
- For every selected point, we calculate its Manhattan
  distance to all N points.
- This results in O(N^2) distance calculations.
- Each successful relaxation can push an entry into the
  priority queue, giving O(N^2 log N) overall.

Space Complexity :
O(N^2) - Worst Case

- MST[] stores whether each point is included in the MST.
- minCost[] stores the minimum known edge cost for each point.
- The priority queue can contain O(N^2) entries in the
  worst case due to multiple updates for the same point.

Idea:
1. Treat every point as a vertex in a complete, undirected
   weighted graph.
2. The edge weight between two points is their Manhattan
   distance:

   weight = |x1 - x2| + |y1 - y2|

3. Start Prim's algorithm from vertex 0:
   - Initialize minCost[0] = 0.
   - Push {0, 0} into the min heap.
4. Extract the point with the smallest connection cost.
5. If the point is already included in the MST, skip it.
6. Otherwise:
   - Mark it as included in the MST.
   - Add its connection cost to minimumCost.
7. Iterate through every point:
   - If it is not yet included in the MST, calculate its
     Manhattan distance from the current point.
   - If this distance is smaller than its current minCost,
     update minCost and push the new pair into the heap.
8. Continue until the priority queue becomes empty.
9. Return minimumCost, which represents the total weight
   of the Minimum Spanning Tree.

Key Insight:
- Prim's algorithm builds the MST by repeatedly selecting
  the cheapest edge connecting an unvisited vertex to the
  already constructed MST.
- minCost[destination] maintains the cheapest known
  connection to the current MST.
- MST[] prevents adding the same vertex more than once.
- Stale priority queue entries are safely ignored using
  the MST[] check.
- Since the graph is complete, every pair of points has
  an edge, so all points become connected.

Complexity Variables:
- N = Number of points.
- The graph is complete, containing N(N-1)/2 possible edges.

Important:
- This implementation does not explicitly construct an
  adjacency list. Manhattan distances are calculated
  dynamically, saving the space required to store all edges.
- For this complete graph, a priority-queue implementation
  takes O(N^2 log N) time. An array-based Prim's algorithm
  can achieve O(N^2) time and O(N) auxiliary space.

------------------------------------------------------------
*/

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {

        priority_queue<
            pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; // Min Heap

        int source = 0;
        int n = points.size();

        vector<bool> MST(n, false);
        vector<int> minCost(n, INT_MAX);

        pq.push({0, source});
        minCost[source] = 0;

        int minimumCost = 0;

        while (!pq.empty()) {

            int u = pq.top().second;
            int currentCost = pq.top().first;
            pq.pop();

            if (MST[u])
                continue;

            MST[u] = true;
            minimumCost += currentCost;

            for (int destination = 0; destination < n; destination++) {

                if (!MST[destination]) {

                    int weight =
                        abs(points[u][0] - points[destination][0]) +
                        abs(points[u][1] - points[destination][1]);

                    if (weight < minCost[destination]) {

                        minCost[destination] = weight;
                        pq.push({weight, destination});
                    }
                }
            }
        }

        return minimumCost;
    }
};