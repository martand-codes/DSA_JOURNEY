/*
------------------------------------------------------------
Problem : LeetCode 399 - Evaluate Division
Pattern : Graph + Breadth-First Search (BFS) + Weighted Graph

Time Complexity :
O(E + Q * (V + E))

- E = Number of equations.
- V = Number of unique variables.
- Q = Number of queries.
- Building the adjacency list takes O(E).
- Each BFS query takes O(V + E) in the worst case.
- Processing all queries takes O(Q * (V + E)).

Space Complexity :
O(V + E + Q)

- Adjacency list requires O(V + E) space.
- BFS queue and visited set require O(V) space.
- Answer array requires O(Q) space.

Idea:
1. Build a weighted, bidirectional graph using the given equations.

2. For every equation:
   Example: a / b = 2.0

   Add two directed edges:
   - a -> b with weight 2.0.
   - b -> a with weight 1.0 / 2.0.

   Each edge represents the division relationship between
   two variables.

3. Process every query independently using BFS.

4. Inside the BFS function:
   - First, check whether both variables exist in the graph.
   - If either variable is missing, return -1.0.
   - If start and target are the same and the variable exists,
     return 1.0.

5. Initialize the BFS:
   - Create a queue storing {variable, accumulatedProduct}.
   - Push {start, 1.0}.
   - Mark start as visited.

6. Perform BFS:
   - Remove the front element from the queue.
   - Extract the current variable and accumulated product.
   - If the current variable is the target, return the product.

7. Explore all adjacent variables:
   - Get the neighboring variable and edge weight.
   - If the neighbor has not been visited:
     - Mark it visited.
     - Push {neighbor, currentProduct * edgeWeight}.

8. If BFS finishes without reaching the target:
   - No connecting path exists.
   - Return -1.0.

9. Store the result of every query in the answer vector
   and return it.

Key Insight:
A division equation can be represented as a weighted graph.

If:
a / b = 2
b / c = 3

Then:
a / c = (a / b) * (b / c) = 6

Therefore, the answer to a query is the product of edge weights
along any valid path from the source variable to the target.

BFS explores the graph while maintaining this accumulated
product until the destination is reached.

Important Concepts:
1. Weighted Graph:
   Each directed edge stores the division ratio between
   two variables.

2. Bidirectional Edges:
   If a / b = k, then:
   - a -> b has weight k.
   - b -> a has weight 1 / k.

3. Breadth-First Search:
   Explores reachable variables level by level until the
   target variable is found.

4. Accumulated Product:
   Instead of maintaining distance or sum, BFS multiplies
   edge weights along the traversal path.

5. Visited Set:
   Prevents revisiting variables and avoids infinite traversal
   in cyclic graphs.

6. Disconnected Components:
   If two variables belong to different connected components,
   no valid division relationship exists.

7. Self Division:
   A known variable divided by itself always equals 1.0.

8. Unknown Variables:
   Even if start == target, the answer is -1.0 when the
   variable does not exist in the graph.

Complexity Variables:
- V = Number of unique variables.
- E = Number of equations.
- Q = Number of queries.
- Graph construction: O(E).
- Each BFS: O(V + E).
- All queries: O(Q * (V + E)).

------------------------------------------------------------
*/


class Solution {
public:
    double bfs(string start, string target, unordered_map<string, vector<pair<string, double>>>& adj) {
        if (!adj.count(start) || !adj.count(target)) {
            return -1.0;
        }
        if (start == target) {
            return 1.0;
        }

        queue<pair<string, double>> Q;
        unordered_set<string> visited;

        Q.push({start, 1.0});
        visited.insert(start);

        while (!Q.empty()) {
            pair<string, double> current = Q.front();
            Q.pop();

            string u = current.first;
            double prod = current.second;

            if (u == target) {
                return prod;
            }

            for (int i = 0; i < adj[u].size(); i++) {
                string v = adj[u][i].first;
                double weight = adj[u][i].second;

                if (!visited.count(v)) {
                    visited.insert(v);
                    Q.push({v, prod * weight});
                }
            }
        }
        return -1.0;
    }

    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        unordered_map<string, vector<pair<string, double>>> adj;

        for (int i = 0; i < equations.size(); i++) {
            string u = equations[i][0];
            string v = equations[i][1];
            double w = values[i];

            adj[u].push_back({v, w});
            adj[v].push_back({u, 1.0 / w});
        }
        vector<double> answer;
        for (int i = 0; i < queries.size(); i++) {
            string start = queries[i][0];
            string target = queries[i][1];
            answer.push_back(bfs(start, target, adj));
        }

        return answer;
    }
};