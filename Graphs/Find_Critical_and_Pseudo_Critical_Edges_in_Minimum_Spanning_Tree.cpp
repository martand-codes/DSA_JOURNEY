/*
------------------------------------------------------------
Problem : LeetCode 1489 - Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree
Pattern : Minimum Spanning Tree (MST) + Kruskal's Algorithm + DSU / Union-Find

Time Complexity :
O(E log E + E² * α(N))

- N = Number of vertices.
- E = Number of edges.
- Sorting all edges by weight takes O(E log E).
- Constructing the initial MST using Kruskal's algorithm takes
  O(E * α(N)) after sorting.
- For every edge, Kruskal's algorithm is executed up to twice:
  1. Excluding the edge to check whether it is critical.
  2. Forcing the edge to check whether it is pseudo-critical.
- Each Kruskal execution takes O(E * α(N)).
- Therefore, the overall complexity is O(E log E + E² * α(N)).

Space Complexity :
O(N + E)

- DSU parent and rank arrays require O(N) space.
- The edge list stores E edges, including their original indices.
- Critical and pseudo-critical result arrays require O(E) space.
- Auxiliary DSU space for each Kruskal execution is O(N).

Idea:
1. Initialize the edge list by appending the original index of
   every edge as its fourth element.

   Each edge now contains:
   [u, v, weight, originalIndex]

   This preserves the original edge indices even after sorting.

2. Sort all edges in ascending order of weight using Kruskal's
   algorithm's standard ordering.

3. Calculate the weight of the original Minimum Spanning Tree
   (MST) by calling:
   kruskal(n, edges, -1, -1)

4. Iterate through every edge and classify it:

   A. Check whether the edge is Critical:
      - Temporarily exclude the current edge.
      - Run Kruskal's algorithm again.
      - If the resulting MST weight is greater than the original
        MST weight, or an MST cannot be formed, the edge is critical.
      - Add its original index to the critical list.

   B. Check whether the edge is Pseudo-Critical:
      - If the edge is not critical, force it into the MST.
      - Run Kruskal's algorithm with this edge selected first.
      - If the resulting MST weight equals the original MST
        weight, the edge is pseudo-critical.
      - Add its original index to the pseudo-critical list.

5. Return both lists:
   - First list: Critical edges.
   - Second list: Pseudo-critical edges.

Kruskal Function:
1. Initialize a fresh DSU for all N vertices.
2. Initialize totalWeight = 0 and edgesUsed = 0.

3. If forceEdge is provided:
   - Add that edge to the MST immediately.
   - Union its two endpoints.
   - Add its weight to totalWeight.
   - Increment edgesUsed.

4. Iterate through all sorted edges:
   - Skip the edge whose index matches skipEdge.
   - Attempt to union its endpoints.
   - If the union succeeds, include the edge in the MST.
   - Add its weight and increment edgesUsed.

5. If edgesUsed != N - 1:
   - A spanning tree could not be formed.
   - Return INT_MAX.

6. Otherwise, return the total MST weight.

Key Insight:
An edge is critical if excluding it increases the minimum
spanning tree's weight or makes a spanning tree impossible.

An edge is pseudo-critical if forcing it into an MST still
allows us to construct a spanning tree with the original
minimum weight.

Instead of trying to identify these edges directly, repeatedly
run Kruskal's algorithm under two conditions:
1. Exclude the edge.
2. Force the edge.

Comparing the resulting MST weights with the original MST
weight gives the classification.

Important Concepts:
1. Minimum Spanning Tree:
   A spanning tree connects all N vertices using exactly N - 1
   edges with minimum possible total weight.

2. Kruskal's Algorithm:
   Sorts edges by weight and greedily selects edges that do not
   create a cycle.

3. Disjoint Set Union:
   Efficiently tracks connected components while selecting edges.

4. Path Compression:
   Optimizes find() by connecting visited nodes directly to
   their component representative.

5. Union by Rank:
   Keeps DSU trees shallow by attaching the smaller-rank tree
   below the larger-rank tree.

6. Critical Edge:
   An edge that must appear in every MST.

7. Pseudo-Critical Edge:
   An edge that appears in at least one MST but is not
   necessarily present in every MST.

8. Edge Exclusion:
   Removing an edge and checking whether the optimal MST
   weight increases.

9. Edge Forcing:
   Including an edge first and checking whether an MST with
   the original optimal weight can still be constructed.

10. Original Edge Index:
    Required because sorting changes the positions of edges,
    while the answer must use their original indices.

Complexity Variables:
- N = Number of vertices.
- E = Number of edges.
- α(N) = Inverse Ackermann function, nearly constant.
- Sorting: O(E log E).
- Repeated Kruskal executions: O(E² * α(N)).

------------------------------------------------------------
*/

class DSU {
public:
    vector<int> par;
    vector<int> rank;

    DSU(int n) {
        par.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            par[i] = i;
        }
    }

    int find(int x) {
        if (par[x] == x) {
            return x;
        }
        return par[x] = find(par[x]);
    }
    bool unionByRank(int a, int b) {
        int parA = find(a);
        int parB = find(b);

        if (parA == parB) {
            return false;
        }

        if (rank[parA] == rank[parB]) {
            par[parB] = parA;
            rank[parA]++;
        } else if (rank[parA] > rank[parB]) {
            par[parB] = parA;
        } else {
            par[parA] = parB;
        }
        return true;
    }
};

class Solution {
public:
    static bool compareWeight(const vector<int>& a, const vector<int>& b) {
        return a[2] < b[2];
    }
    int kruskal(int n, vector<vector<int>>& edges, int skipEdge, int forceEdge) {
        DSU dsu(n);
        int totalWeight = 0;
        int edgesUsed = 0;

        if (forceEdge != -1) {
            int u = edges[forceEdge][0];
            int v = edges[forceEdge][1];
            int w = edges[forceEdge][2];

            dsu.unionByRank(u, v);
            totalWeight += w;
            edgesUsed++;
        }

        for (int i = 0; i < edges.size(); i++) {
            if (i == skipEdge) {
                continue;
            }

            int u = edges[i][0];
            int v = edges[i][1];
            int w = edges[i][2];

            if (dsu.unionByRank(u, v)) {
                totalWeight += w;
                edgesUsed++;
            }
        }
        if (edgesUsed != n - 1) {
            return INT_MAX;
        }
        return totalWeight;
    }

    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {

        for (int i = 0; i < edges.size(); i++) {
            edges[i].push_back(i); 
        }

        sort(edges.begin(), edges.end(), compareWeight);

        int mstWeight = kruskal(n, edges, -1, -1);

        vector<int> critical;
        vector<int> pseudoCritical;
        for (int i = 0; i < edges.size(); i++) {
            int origIdx = edges[i][3];

            if (kruskal(n, edges, i, -1) > mstWeight) {
                critical.push_back(origIdx);
            } else if (kruskal(n, edges, -1, i) == mstWeight) {
                pseudoCritical.push_back(origIdx);
            }
        }

        return {critical, pseudoCritical};
    }
};