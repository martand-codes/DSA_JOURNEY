/*
------------------------------------------------------------
Problem : 1462. Course Schedule IV
Pattern : Topological Sorting - Kahn's Algorithm
          + BFS + Transitive Closure
          + Dynamic Programming on DAG

Time Complexity :
O(V^2 + E * V + Q)

- V = Number of courses.
- E = Number of prerequisite relationships.
- Q = Number of queries.

1. Building the adjacency list and indegree array:
   O(V + E)

2. Initializing the prerequisite boolean matrix:
   O(V^2)

3. BFS:
   - Every vertex is processed once.
   - Every edge is processed once.
   - For every processed edge (u, v), iterate through
     all V courses to identify existing prerequisites of u.
   - This takes O(E * V).

4. Answering queries:
   O(Q), since each query requires an O(1) matrix lookup.

Overall: O(V^2 + E * V + Q)

Space Complexity :
O(V^2 + E)

- adj[] stores the directed graph: O(V + E).
- indegrees[] stores incoming edge counts: O(V).
- isPrerequisite[][] stores prerequisite relationships:
  O(V^2).
- BFS queue and answer vector: O(V + Q).

Overall: O(V^2 + E + Q)

Idea:
1. Construct a directed graph using an adjacency list.

   For every prerequisite pair:
   [u, v]

   Add the directed edge:

   u -> v

   This means course u is a prerequisite of course v.

2. Calculate the indegree of every course:
   - indegree[v] represents the number of incoming
     prerequisite relationships.
   - Increment indegree[v] for every edge u -> v.

3. Initialize Kahn's BFS:
   - Insert all courses having indegree 0 into the queue.
   - These courses have no prerequisites.

4. Create a boolean matrix isPrerequisite[V][V]:
   - isPrerequisite[u][v] indicates whether course u
     is a prerequisite of course v.
   - Initially, all relationships are false.

5. Process courses using BFS:
   - Extract a course u from the queue.
   - Traverse all its outgoing neighbors v.

6. For every direct edge u -> v:
   - Mark isPrerequisite[u][v] = true.
   - This establishes the direct prerequisite relationship.

7. Handle transitive relationships:
   - Iterate through every course t.
   - If isPrerequisite[t][u] is true, then t is also
     a prerequisite of v.

   Therefore:

   isPrerequisite[t][v] = true

   This propagates all previously discovered prerequisites
   of u to its dependent course v.

8. Decrease indegree[v]:
   - If indegree[v] becomes zero, insert v into the queue.
   - This ensures that all incoming prerequisite relationships
     have been processed before v is processed.

9. Answer the queries:
   - For every query [u, v], check isPrerequisite[u][v].
   - Append the boolean result to the answer vector.

10. Return the answer vector.

Key Insight:
- A prerequisite relationship is transitive.
- If A is a prerequisite of B, and B is a prerequisite
  of C, then A is also a prerequisite of C.
- Topological sorting ensures that all prerequisite
  information for a course is available before its
  outgoing edges are processed.
- The boolean matrix stores both direct and indirect
  prerequisite relationships.
- Once the matrix is constructed, every query can be
  answered in O(1) time.

Important Concepts:
- Kahn's Algorithm: Processes courses in topological order.
- Transitive Closure: Determines reachability between
  every pair of vertices in a directed graph.
- Boolean Matrix: Stores whether one course is reachable
  from another.
- Dynamic Programming: Previously computed prerequisite
  relationships are reused to derive new relationships.
- DAG Property: The topological propagation approach
  relies on the prerequisite graph being acyclic.

Difference from Course Schedule II (LC 210):
- LC 210: Finds one valid topological ordering.
- LC 1462: Uses topological ordering to calculate all
  direct and indirect prerequisite relationships.
- Instead of returning the ordering, it answers whether
  one course is a prerequisite of another.

Complexity Variables:
- V = Number of courses.
- E = Number of prerequisite relationships.
- Q = Number of queries.

------------------------------------------------------------
*/

class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        vector<vector<int>> adj(numCourses);
        vector<int> indegrees(numCourses, 0);

        for(int i = 0; i < prerequisites.size(); i++) {
            int req = prerequisites[i][0];
            int course = prerequisites[i][1];

            adj[req].push_back(course);
            indegrees[course]++;
        }

        queue<int> Q;
        for(int i = 0; i < numCourses; i++) {
            if(indegrees[i] == 0) {
                Q.push(i);
            }
        }

        // Boolean Table
        vector<vector<bool>> isPrerequisite(numCourses, vector<bool>(numCourses, false));

        // BFS
        while(!Q.empty()) {
            int u = Q.front();
            Q.pop();

            for(int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];

                isPrerequisite[u][v] = true;

                // Transitive Realtion
                for(int t = 0; t < numCourses; t++) {
                    if(isPrerequisite[t][u]) {
                        isPrerequisite[t][v] = true;
                    }
                }
                indegrees[v]--;
                if(indegrees[v] == 0) {
                    Q.push(v);
                }
            }
        }

        // Final Answer bool Fetching
        vector<bool> answer;
        for(int i = 0; i < queries.size(); i++) {
            int u = queries[i][0];
            int v = queries[i][1];
            answer.push_back(isPrerequisite[u][v]);
        }
        return answer;
    }
};