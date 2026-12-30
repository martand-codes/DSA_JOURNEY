/*
------------------------------------------------------------
Problem : 295. Find Median from Data Stream
Pattern : Two Heaps / Max-Heap / Min-Heap / Dynamic Data Structure

Time Complexity :

1. addNum():
   O(log N)
   - Insertion into either heap takes O(log N).
   - Rebalancing requires at most one additional heap
     insertion and removal, each taking O(log N).

2. findMedian():
   O(1)
   - The median is obtained directly from the heap tops.

Space Complexity : O(N)
- Both heaps together store all N elements.
- Each element belongs to exactly one heap.

Idea:
1. Maintain two heaps to divide the incoming numbers
   into two halves:

   - lowerHalf: Max-heap containing the smaller half.
   - upperHalf: Min-heap containing the larger half.

2. addNum(num):
   - If the lower heap is empty or num is smaller than
     or equal to its maximum element, insert num into
     lowerHalf.
   - Otherwise, insert num into upperHalf.

3. Balance the heaps:
   - If lowerHalf contains more than one extra element,
     move its maximum element to upperHalf.
   - If upperHalf contains more elements than lowerHalf,
     move its minimum element to lowerHalf.

4. Maintain the following size invariant:
   - lowerHalf.size() == upperHalf.size()
     OR
   - lowerHalf.size() == upperHalf.size() + 1.

5. findMedian():
   - If lowerHalf contains one extra element, its top
     is the median.
   - Otherwise, calculate the average of the two heap tops.

Key Insight:
Dividing the numbers into two balanced halves allows
the median to be accessed directly without sorting
the entire data stream.

The max-heap provides the largest element of the smaller
half, while the min-heap provides the smallest element
of the larger half.

Important Concepts:
- Two Heaps: Efficiently maintain the lower and upper halves.
- Max-Heap: Stores the smaller half of the numbers.
- Min-Heap: Stores the larger half of the numbers.
- Heap Balancing: Keeps the sizes equal or makes the
  lower heap contain exactly one extra element.
- Ordering Invariant:
  lowerHalf.top() <= upperHalf.top() whenever both
  heaps are non-empty.
- Dynamic Median: Supports insertion and median retrieval
  without sorting after every insertion.

Complexity Variables:
- N = Total number of elements inserted into the stream.

Implementation Note:
For extremely large integer values, calculate the average
using long long to avoid integer overflow:

    return ((long long)lowerHalf.top() +
            upperHalf.top()) / 2.0;

------------------------------------------------------------
*/

class MedianFinder {
public:
    priority_queue<int> lowerHalf; // max-heap
    priority_queue<int, vector<int>, greater<int>> upperHalf; // min-heap

    MedianFinder() { }
    
    void addNum(int num) {
        if (lowerHalf.empty() || num <= lowerHalf.top()) {
            lowerHalf.push(num);
        } else {
            upperHalf.push(num);
        }

        // Balance the heaps
        if (lowerHalf.size() > upperHalf.size() + 1) {
            upperHalf.push(lowerHalf.top());
            lowerHalf.pop();
        } 
        else if (upperHalf.size() > lowerHalf.size()) {
            lowerHalf.push(upperHalf.top());
            upperHalf.pop();
        }
    }
    
    double findMedian() {
        if (lowerHalf.size() > upperHalf.size()) {
            return lowerHalf.top();
        } else {
            return (lowerHalf.top() + upperHalf.top()) / 2.0;
        }
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */