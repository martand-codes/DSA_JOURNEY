/*
------------------------------------------------------------
Problem : Network Delay Time (LeetCode 743)
Pattern : Graphs / Dijkstra's Algorithm / Adjacency List /
          Min Heap (Priority Queue) / Shortest Path /
          Edge Relaxation

Time Complexity :
O((V + E) * log V)

- V = Number of vertices (nodes).
- E = Number of directed edges.
- Building the adjacency list takes O(V + E) time.
- Each vertex can be processed through the priority queue.
- Each edge can trigger a relaxation and a priority queue
  insertion.
- Priority queue operations take O(log V) time.
- Therefore, the overall complexity is O((V + E) * log V).

Space Complexity :
O(V + E)

- Adjacency list requires O(V + E) space.
- Distance array requires O(V) space.
- Priority queue can contain up to O(E) entries.
- Overall auxiliary space complexity is O(V + E).

Idea:
1. Build an adjacency list to represent the directed,
   weighted graph.

       adj[u].push_back({v, w});

   Each entry represents a directed edge from node u to
   node v with transmission time w.

2. Initialize the distance array:

       dist[i] = INT_MAX

   INT_MAX represents that a node has not yet been reached.

3. Set the source node's distance to zero:

       dist[k] = 0

   The transmission time from the source node to itself
   is zero.

4. Initialize a min heap (priority queue) storing pairs:

       {distance, node}

   Use greater<pair<int, int>> so that the node with the
   smallest currently known distance is processed first.

5. Push the source node into the priority queue:

       pq.push({0, k});

6. Apply Dijkstra's Algorithm while the priority queue
   is not empty.

   - Extract the node having the smallest distance.
   - Retrieve its current distance d and node u.
   - If d > dist[u], skip processing because this is
     an outdated priority queue entry.

7. Traverse every outgoing edge of the current node u.

   For each adjacent node v with edge weight w:

       newDistance = dist[u] + w

   Perform the relaxation step:

       if (dist[u] + w < dist[v])

   If a shorter path is found:

   - Update dist[v].
   - Push the updated distance and node into the min heap.

8. Once the priority queue becomes empty, the shortest
   distances from source k to all reachable nodes have
   been calculated.

9. Traverse the distance array from node 1 to node n.

   - If any node still has distance INT_MAX, it is
     unreachable from the source. Return -1.
   - Otherwise, calculate the maximum shortest-path
     distance among all nodes.

10. Return max_time.

Key Insight:
The problem asks for the minimum time required for a signal
to reach every node in the network.

Since the signal can travel through multiple paths, we need
the shortest distance from the source node k to every other
node.

Dijkstra's Algorithm efficiently calculates these shortest
distances when all edge weights are non-negative.

The final answer is:

    Network Delay Time = Maximum Shortest-Path Distance

Why Maximum Distance?
The signal reaches each node at its own shortest-path time.
The entire network receives the signal only when the
farthest reachable node receives it.

Why Min Heap?
The min heap ensures that the node with the smallest
tentative distance is processed first.

This allows Dijkstra's Algorithm to efficiently determine
shortest paths without repeatedly scanning every vertex.

Why the Relaxation Step?

    if (dist[u] + w < dist[v])

This checks whether travelling from the source to u and
then taking the edge (u, v) produces a shorter path to v.

If it does, update dist[v] and reconsider v using the
priority queue.

Why Check d > dist[u]?
The same node can enter the priority queue multiple times
when shorter paths are discovered.

An older entry may contain an outdated distance.

Skipping it avoids unnecessary processing.

Important Graph Concepts:
- Adjacency List: Stores outgoing edges for every vertex.
- Weighted Directed Graph: Every edge has a direction
  and an associated transmission time.
- Dijkstra's Algorithm: Finds shortest paths from a
  single source in a graph with non-negative edge weights.
- Min Heap: Efficiently retrieves the smallest tentative
  distance.
- Relaxation: Updates a node's shortest known distance.
- Unreachable Nodes: Represented using INT_MAX.

Complexity Variables:
V = Number of vertices (n).
E = Number of directed edges (times.size()).

Important Assumption:
Dijkstra's Algorithm requires non-negative edge weights.
The problem guarantees positive transmission times.

------------------------------------------------------------
*/

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        
        // Adjacency List
        vector<vector<pair<int, int>>> adj (n + 1);
        // Filling the list
        for(int i = 0; i < times.size(); i++) {
            int u = times[i][0];
            int v = times[i][1];
            int w = times[i][2];
            adj[u].push_back({v, w});
        }
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;

        // Min Heap Setup
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, k}); // {distance, currentNode}

        // Dijkstra's
        while (!pq.empty()) {
            pair<int, int> current = pq.top();
            pq.pop();
            int d = current.first;   
            int u = current.second; 

            if (d > dist[u]) {
                continue;
            }
            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first; 
                int w = adj[u][i].second; 

                // Relaxation step
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        int max_time = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) {
                return -1; 
            }
            max_time = max(max_time, dist[i]);
        }

        return max_time;
    }
};