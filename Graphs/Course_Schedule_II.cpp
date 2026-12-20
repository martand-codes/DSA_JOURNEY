/*
------------------------------------------------------------
Problem : 210. Course Schedule II
Pattern : Topological Sorting - Kahn's Algorithm
          + Breadth-First Search (BFS)
          + Directed Acyclic Graph (DAG)

Time Complexity :
O(V + E)

- V = Number of courses.
- E = Number of prerequisite relationships.
- Building the adjacency list takes O(V + E).
- Calculating indegrees takes O(E).
- Initializing the queue takes O(V).
- BFS processes every vertex once and every directed
  edge once.

Overall: O(V + E)

Space Complexity :
O(V + E)

- adj[] stores the directed graph using an adjacency list.
- indegree[] stores the incoming edge count for each course.
- answer[] stores the topological ordering.
- The BFS queue can contain up to O(V) courses.

Idea:
1. Construct a directed graph using an adjacency list.

   For every prerequisite pair:
   [course, prerequisite]

   Add the directed edge:

   prerequisite -> course

   This represents that the prerequisite course must
   be completed before taking the dependent course.

2. Maintain an indegree array:
   - indegree[i] represents the number of prerequisites
     that course i still needs.
   - Increment indegree[course] for every prerequisite edge.

3. Initialize BFS:
   - Iterate through all courses.
   - Insert every course with indegree 0 into the queue.
   - These courses have no remaining prerequisites and
     can be completed immediately.

4. Process courses using Kahn's Algorithm:
   - Extract a course u from the queue.
   - Add u to the answer because all its prerequisites
     have already been completed.

5. Explore all outgoing neighbors of u:
   - For every dependent course v, decrement indegree[v].
   - This represents completing one of its prerequisites.

6. If indegree[v] becomes 0:
   - All prerequisites of v have now been completed.
   - Insert v into the queue.

7. Continue until the queue becomes empty.

8. Check whether all courses were processed:
   - If answer.size() == numCourses, return answer.
   - Otherwise, a cycle exists in the directed graph,
     making it impossible to complete all courses.
     Return an empty vector.

Key Insight:
- A valid course ordering is a Topological Sort of the
  prerequisite graph.
- Kahn's Algorithm repeatedly selects vertices with
  indegree 0 and removes their outgoing edges.
- If every vertex is processed, the graph is a DAG and
  a valid ordering exists.
- If some vertices remain unprocessed, they belong to
  or depend on a cycle, so no valid ordering exists.

Important Concepts:
- Directed Graph: Prerequisite relationships determine
  the direction of edges.
- Indegree: Tracks how many prerequisites remain for
  each course.
- BFS: Processes courses whose indegree becomes zero.
- Topological Sorting: Produces an ordering where every
  prerequisite appears before its dependent course.
- Cycle Detection: A directed cycle prevents a complete
  topological ordering.

Difference from Course Schedule I (LC 207):
- LC 207: Only determines whether completing all courses
  is possible. Returns a boolean.
- LC 210: Returns the actual valid course ordering.
- Both can be solved using Kahn's Algorithm or DFS-based
  Topological Sorting.

Complexity Variables:
- V = numCourses.
- E = prerequisites.size().

------------------------------------------------------------
*/


class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // Kahn's + BFS
        vector<vector<int>> adj(numCourses);
        vector<int> indegree(numCourses, 0);

        for(int i = 0; i < prerequisites.size(); i++) {
            int course = prerequisites[i][0];
            int req = prerequisites[i][1];

            adj[req].push_back(course);
            indegree[course]++;
        }

        // BFS
        vector<int> answer;
        queue<int> Q;
        for(int i = 0; i < numCourses; i++) {
            if(indegree[i] == 0) {
                Q.push(i);
            }
        }
        while(!Q.empty()) {
            int u = Q.front();
            Q.pop();
            answer.push_back(u);

            for(int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                indegree[v]--;

                if(indegree[v] == 0) {
                    Q.push(v);
                }
            }
        }
        if(answer.size() == numCourses) {
            return answer;
        }
        return {};
    }
};