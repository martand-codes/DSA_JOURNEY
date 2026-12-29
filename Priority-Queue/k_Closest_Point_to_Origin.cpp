/*
------------------------------------------------------------
Problem : 973. K Closest Points to Origin
Pattern : Min-Heap (Priority Queue) / Distance-Based Sorting

Time Complexity : O(N log N + K log N)
- Inserting all N points into the min-heap takes O(N log N).
- Extracting the K closest points takes O(K log N).

Space Complexity : O(N)
- The priority queue stores all N points.
- The result vector stores K points.
- Auxiliary space excluding the output is O(N).

Idea:
1. Create a min-heap that stores each point along with its
   squared Euclidean distance from the origin.
2. For every point (x, y):
   - Calculate its squared distance: x*x + y*y.
   - Insert the distance and coordinates into the min-heap.
3. Since the heap is a min-heap, the point with the smallest
   squared distance is always at the top.
4. Extract the top K elements from the heap.
5. Store their coordinates in the result vector.
6. Return the K closest points.

Key Insight:
The Euclidean distance is:

    distance = sqrt(x*x + y*y)

Since square root is monotonically increasing, comparing
squared distances gives the same ordering as comparing
actual distances.

Therefore, square root calculation is unnecessary.

Important Concepts:
- Min-Heap: Retrieves the point with the smallest distance.
- Euclidean Distance: Measures the distance from the origin.
- Squared Distance: Avoids unnecessary square root operations.
- Priority Queue: Maintains elements based on distance.
- Pair: Stores the distance along with the point coordinates.

Complexity Variables:
- N = Total number of points.
- K = Number of closest points required.

------------------------------------------------------------
*/

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        using Pair = pair<int, pair<int, int>>;
        priority_queue<Pair, vector<Pair>, greater<Pair>> pq;
        for(auto vec : points){
            int x = vec[0];
            int y = vec[1];
            pq.push({x*x + y*y, {x, y}});
        } 
        vector<vector<int>>res;
        while(k--){
            int x = pq.top().second.first;
            int y = pq.top().second.second;
            res.push_back({x, y});
            pq.pop();
        }
        return res;
    }
};