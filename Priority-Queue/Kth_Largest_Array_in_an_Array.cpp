/*
------------------------------------------------------------
Problem : 215. Kth Largest Element in an Array
Pattern : Min-Heap (Priority Queue) / Top-K Elements

Time Complexity : O(N log K)
- Iterate through all N elements.
- Each insertion takes O(log K) because the heap contains
  at most K elements.
- If the heap size exceeds K, remove the smallest element
  in O(log K) time.

Space Complexity : O(K)
- The min-heap stores at most K elements.

Idea:
1. Create a min-heap to maintain the K largest elements
   encountered so far.
2. Iterate through every element in the input array:
   - Insert the current element into the min-heap.
   - If the heap size exceeds K, remove the smallest element.
3. This ensures that the heap always retains the K largest
   elements processed so far.
4. After processing all elements, the heap contains the
   K largest elements in the array.
5. The smallest element among these K elements is at the
   root of the min-heap.
6. Return the heap's top element as the Kth largest element.

Key Insight:
Maintaining a min-heap of size K allows us to discard
elements that cannot belong to the K largest elements.
The root of the heap represents the Kth largest element
after all elements have been processed.

Important Concepts:
- Min-Heap: Keeps the smallest selected element at the root.
- Top-K Elements: Retains only the K largest values.
- Heap Size Invariant: The heap never exceeds K elements
  after each iteration.
- Duplicate Elements: Are counted separately, as required
  when finding the Kth largest element.
- Optimization: No need to sort the entire array.

Complexity Variables:
- N = Number of elements in the input array.
- K = Position of the required largest element.

------------------------------------------------------------
*/

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> minheap;
        for(int i: nums){
            minheap.push(i);
            if(minheap.size() > k){
                minheap.pop();
            }
        }
        
        return minheap.top();

    }
};