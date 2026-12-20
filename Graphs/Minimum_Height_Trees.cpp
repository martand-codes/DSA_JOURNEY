/*
------------------------------------------------------------
Problem : 310. Minimum Height Trees
Pattern : Breadth-First Search (BFS)
          + Topological Sorting
          + Leaf Trimming Algorithm
          + Undirected Graph

Time Complexity :
O(V + E)

- V = Number of vertices (nodes).
- E = Number of edges.
- Building the adjacency list and degree array takes O(V + E).
- Initializing the queue with all leaf nodes takes O(V).
- Each node is removed from the graph at most once.
- Each edge is processed at most twice because the graph
  is undirected.

Overall: O(V + E)

Space Complexity :
O(V + E)

- adj[] stores the undirected graph: O(V + E).
- degrees[] stores the degree of every vertex: O(V).
- BFS queue stores at most O(V) nodes.
- answer[] stores at most 2 remaining nodes.

Idea:
1. Handle the special case:
   - If n == 1, return {0}.
   - A single-node tree is already its own root and
     has a height of 0.

2. Construct an undirected graph using an adjacency list.
   - For every edge (u, v):
       a. Add v to adj[u].
       b. Add u to adj[v].
       c. Increment degrees[u] and degrees[v].

3. Identify all leaf nodes:
   - A leaf node in a tree has exactly one neighbor.
   - Insert every node with degree 1 into the BFS queue.

4. Initialize leftNodes = n.
   - This tracks the number of nodes remaining after
     repeatedly removing leaf layers.

5. Perform BFS using the Leaf Trimming Algorithm:
   - Continue while leftNodes > 2.
   - Store the current queue size as leafCount.
   - Subtract leafCount from leftNodes.

6. Remove the current layer of leaves:
   - Extract each leaf from the queue.
   - Traverse all its adjacent nodes.
   - Decrease the degree of every adjacent node because
     its connection to the removed leaf no longer exists.
   - If an adjacent node's degree becomes 1, it has
     become a new leaf.
   - Insert this new leaf into the queue.

7. Repeat the process layer by layer until at most
   two nodes remain.

8. Collect all remaining nodes from the queue.
   - These nodes are the centers of the tree.
   - Return them as the Minimum Height Tree roots.

Key Insight:
- The root of a Minimum Height Tree must be located
  at the center of the tree.
- A tree can have either:
    a. One center (odd number of nodes in its diameter).
    b. Two centers (even number of nodes in its diameter).
- Repeatedly removing leaf nodes from the outside
  gradually moves towards the center.
- Once at most two nodes remain, those nodes are the
  optimal roots that minimize the tree height.

Important Concepts:
- Leaf Trimming: Removes the outermost layer of a tree
  in each iteration.
- Degree Array: Tracks the number of remaining neighbors
  of each node.
- BFS: Processes leaves level by level.
- Tree Center: The central node or two central nodes
  of a tree's diameter.
- Topological-Style Processing: Nodes become eligible
  for removal as their degree decreases to 1.

Why Stop at Two Nodes?
- A tree has either one or two centers.
- Removing nodes beyond the center would destroy the
  actual minimum-height roots.
- The final queue therefore contains exactly the
  required center node(s).

Complexity Variables:
- V = Number of nodes.
- E = Number of edges.
- For a valid tree, E = V - 1.

------------------------------------------------------------
*/

class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        
        if(n == 1) {
            return {0};
        }
        vector<vector<int>> adj(n);
        vector<int> degrees(n, 0); // Undirected Graph

        for(int i = 0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];

            // Bidirectional
            adj[u].push_back(v);
            adj[v].push_back(u);
            degrees[u]++;
            degrees[v]++;
        }

        queue<int> Q;
        for(int i = 0; i < n; i++) {
            if(degrees[i] == 1) {
                Q.push(i);
            }
        }

        int leftNodes = n;
        while(leftNodes > 2) {
            int leafCount = Q.size();
            leftNodes -= leafCount;

            for(int l = 0; l < leafCount; l++) {
                int leaf = Q.front();
                Q.pop();

                for(int i = 0; i < adj[leaf].size(); i++) {
                    int child = adj[leaf][i];
                    degrees[child]--;

                    if(degrees[child] == 1) {
                        Q.push(child);
                    }
                }
            }
        }
        vector<int> answer;
        while(!Q.empty()) {
            answer.push_back(Q.front());
            Q.pop();
        }
        return answer;
    }
};