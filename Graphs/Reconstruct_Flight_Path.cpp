/*
------------------------------------------------------------
Problem : LeetCode 332 - Reconstruct Itinerary
Pattern : Graph + DFS + Hierholzer's Algorithm + Min Heap

Time Complexity :
O(E log E)

- E = Number of airline tickets.
- Building the adjacency list using priority queues takes
  O(E log E) due to heap insertions.
- Every ticket is processed exactly once because each edge
  is removed from the priority queue during DFS.
- Each heap removal takes O(log E).
- Reversing the final itinerary takes O(E).
- Overall time complexity is O(E log E).

Space Complexity :
O(E)

- Adjacency list stores all E tickets.
- The DFS recursion stack can take O(E) space in the
  worst case.
- The itinerary stores E + 1 airports.
- Overall auxiliary space is O(E).

Idea:
1. Build a directed graph using the given airline tickets.

2. Use an unordered_map where:
   - Key = Departure airport.
   - Value = Min heap of destination airports.

3. Store destinations in a min heap using:
   greater<string>

   This ensures that the lexicographically smallest available
   destination is always processed first.

4. Start DFS from "JFK".

5. Inside DFS:
   - While the current airport has outgoing tickets:
     - Extract the lexicographically smallest destination.
     - Remove that ticket from the priority queue.
     - Recursively perform DFS from the destination.

6. Once the current airport has no unused outgoing tickets:
   - Add the current airport to the itinerary.

7. After DFS completes:
   - The itinerary is constructed in reverse order because
     airports are added after all their outgoing edges
     have been processed.

8. Reverse the itinerary to obtain the correct travel order.

9. Return the reconstructed itinerary.

Key Insight:
This problem requires using every ticket exactly once while
producing the lexicographically smallest valid itinerary.

A normal DFS that adds airports immediately when visiting them
may produce an incorrect route because some outgoing tickets
might need to be used later.

Hierholzer's Algorithm solves this by adding a vertex to the
result only after all its outgoing edges have been exhausted.

The min heap ensures that the smallest available destination
is always explored first, producing the lexicographically
smallest valid Eulerian path.

Important Concepts:
1. Directed Graph:
   Each ticket represents a directed edge from one airport
   to another.

2. Eulerian Path:
   A path that traverses every edge exactly once.
   Here, every airline ticket must be used exactly once.

3. Hierholzer's Algorithm:
   Constructs an Eulerian path by recursively exploring
   unused edges and adding vertices after exhausting them.

4. Min Heap:
   Maintains destinations in lexicographical order so that
   the smallest available airport is processed first.

5. Postorder DFS:
   Airports are added to the itinerary only after all their
   outgoing edges have been consumed.

6. Reverse Traversal:
   Since vertices are added in postorder, reversing the
   resulting vector produces the final itinerary.

7. Edge Removal:
   Every ticket is popped from the priority queue exactly once,
   ensuring that no ticket is reused.

Complexity Variables:
- E = Number of airline tickets.
- V = Number of unique airports.
- Building the adjacency list: O(E log E).
- Processing all edges with DFS and heap removal:
  O(E log E).
- Reversing the itinerary: O(E).
- Total: O(E log E).

------------------------------------------------------------
*/



class Solution {
public:
    void dfs(string u,
             unordered_map<string, priority_queue<string, vector<string>, greater<string>>>& adj,
             vector<string>& itinerary) {

        while (!adj[u].empty()) {
            string nextAirport = adj[u].top();
            adj[u].pop(); 

            dfs(nextAirport, adj, itinerary);
        }

        itinerary.push_back(u);
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, priority_queue<string, vector<string>, greater<string>>> adj;

        for (int i = 0; i < tickets.size(); i++) {
            string from = tickets[i][0];
            string to = tickets[i][1];
            adj[from].push(to);
        }
        vector<string> itinerary;
        dfs("JFK", adj, itinerary);
        reverse(itinerary.begin(), itinerary.end());

        return itinerary;
    }
};