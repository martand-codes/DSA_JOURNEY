/*
------------------------------------------------------------
Problem : 1046. Last Stone Weight
Pattern : Max-Heap (Priority Queue) / Greedy Simulation

Time Complexity : O(N log N)
- Building the max-heap takes O(N).
- Each iteration extracts the two heaviest stones in O(log N).
- At most N - 1 smashing operations are performed.
- Inserting the remaining stone also takes O(log N).

Space Complexity : O(N)
- The priority queue can store at most N stones.

Idea:
1. Build a max-heap containing all stone weights.
2. While more than one stone remains:
   - Extract the two heaviest stones, y and x.
   - If both stones have equal weight, both are destroyed.
   - Otherwise, the heavier stone survives with weight y - x.
   - Insert the remaining stone back into the max-heap.
3. Once the process ends:
   - If the heap is empty, return 0.
   - Otherwise, return the weight of the remaining stone.

Key Insight:
A max-heap allows efficient access to the two heaviest
stones at every step. Since the problem always requires
smashing the two heaviest stones, a max-heap is the ideal
data structure for simulating the process.

Important Concepts:
- Max-Heap: Keeps the largest element at the root.
- Greedy Simulation: Always selects the two heaviest stones.
- Heap Operations: Extracting and inserting elements take
  O(log N) time.
- Equal Weights: Both stones are completely destroyed.
- Priority Queue: Automatically maintains the required
  ordering after every operation.

Complexity Variables:
- N = Number of stones initially present.
- At most N - 1 smashing operations are performed.

------------------------------------------------------------
*/

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(), stones.end());
        while(pq.size() > 1) {
            int y = pq.top(); 
            pq.pop();
            int x = pq.top();
            pq.pop();
            if (y != x) {
                pq.push(y - x);
            }
        }
        if (pq.size() == 0) return 0;
        return pq.top();

    }
};