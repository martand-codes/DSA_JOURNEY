/*
Algorithm : Breadth First Search (BFS)
Data Structure : Queue
Traversal : Level-by-Level
Time Complexity : O(V + E)
Space Complexity : O(V)

Idea:
- BFS explores the graph level by level starting from a source vertex.
- A Queue is used to process vertices in FIFO (First In First Out) order.
- A visited array prevents revisiting the same vertex.
- Every unvisited neighbour is marked as visited and pushed into the queue.

Pattern:
1. Push the source vertex into the queue.
2. Mark it as visited.
3. While the queue is not empty:
   - Pop the front vertex.
   - Process the current vertex.
   - Visit all unvisited neighbours.
   - Mark them visited and push them into the queue.

Applications:
- Shortest Path in an Unweighted Graph
- Connected Components
- Level Order Traversal of Trees
- Network Broadcasting
- Web Crawling
- Finding Minimum Number of Edges
*/

// It is written by Queue
void BFS () {
    queue<int> Q;
    vector<bool> visited(V, false); // Bool Vector to prevent Visited Vertex and V == No of vertices
    Q.push(0); // Or the Source Vertex;
    visited[0] = true; // Marked the Source Vertex as visited

    // Now the Looping
    while(!Q.empty()) {
        int u = Q.front(); // The current Vertex Inside the Queue
        Q.pop(); // Pop the Current Vertex

        // For Tackling Neighbours
        list<int> neighbours = l[u]; // u ---- v
        for(int v : neighbours) {
            if(!visited[v]) { // IFF Not Visited
                visited[v] = true;
                Q.push(v);
            }
        }
    }
}


// Vector BFS

int shortestPathBFS(int n, vector<vector<int>>& adj, int start, int target) {
    // 1. Setup Queue storing {current_node, steps_taken}
    queue<pair<int, int>> q;
    q.push({start, 0});

    // 2. Setup Visited array so we never visit the same node twice
    vector<bool> visited(n, false);
    visited[start] = true; // ALWAYS mark visited right when you push!

    // 3. Main BFS Loop
    while (!q.empty()) {
        // Grab the front element (oldest in queue)
        pair<int, int> current = q.front();
        q.pop();

        int u = current.first;      // current node
        int steps = current.second; // how many steps to reach u

        // Check if we reached our goal
        if (u == target) {
            return steps;
        }

        // 4. Explore all neighbors of u
        for (int i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];

            // If neighbor hasn't been visited yet, mark it and push it
            if (!visited[v]) {
                visited[v] = true;
                q.push({v, steps + 1});
            }
        }
    }

    // Target was never reached
    return -1;
}