/*
------------------------------------------------------------
Problem : 703. Kth Largest Element in a Stream
Pattern : Min-Heap (Priority Queue) / Top-K Elements

Time Complexity :
- Constructor: O(N log K)
  - Each element is inserted into the heap only when it belongs
    to the current K largest elements.
  - Heap operations take O(log K).
- add(): O(log K)
  - Insertion and removal each take O(log K).
  - If the value is not among the K largest elements, no
    heap operation is performed.

Space Complexity : O(K)
- The min-heap stores at most K elements.

Idea:
1. Maintain a min-heap containing only the K largest elements
   encountered so far.
2. The heap's top represents the smallest element among these
   K largest elements, which is the Kth largest element.
3. During initialization:
   - Insert elements until the heap contains K elements.
   - If the heap is full, compare the incoming element with
     the heap's minimum.
   - If the incoming element is larger, insert it and remove
     the smallest element.
4. During each add(val) operation:
   - If the heap contains fewer than K elements, insert val.
   - Otherwise, insert val only if it is greater than the
     current heap minimum, then remove the minimum.
5. Return the heap's top as the Kth largest element.

Key Insight:
A min-heap of size K efficiently maintains the K largest
elements seen so far. Its root is always the smallest among
those K elements, making it the Kth largest element in the
entire stream.

Important Concepts:
- Min-Heap: Keeps the smallest of the selected K elements
  accessible at the root.
- Top-K Elements: Only the K largest values need to be stored.
- Streaming Data: Processes incoming values without storing
  the entire stream.
- Heap Size Invariant: The heap never contains more than K
  elements.
- Duplicate Values: Are handled naturally by the heap.

Complexity Variables:
- N = Number of elements in the initial array.
- K = Required largest element's position.
- Each add() operation processes one incoming value.

------------------------------------------------------------
*/

class KthLargest {
public:
    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int num : nums) {
            if (minHeap.size() < k) {
                minHeap.push(num);
            } else if (num > minHeap.top()) {
                minHeap.push(num);
                if (minHeap.size() > k) {
                    minHeap.pop();
                }
            }
        }
    }

    int add(int val) {
        if (minHeap.size() < k) {
            minHeap.push(val);
        } else if (val > minHeap.top()) {
            minHeap.push(val);
            minHeap.pop();
        }
        return minHeap.top();
    }

private:
    int k;
    priority_queue<int, vector<int>, greater<int>> minHeap;  // Min-heap to store the k largest elements
};

/**
 * Your KthLargest object will be instantiated and called as such:
 * KthLargest* obj = new KthLargest(k, nums);
 * int param_1 = obj->add(val);
 */