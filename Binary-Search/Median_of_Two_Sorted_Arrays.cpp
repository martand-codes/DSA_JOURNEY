/*
------------------------------------------------------------
Problem : LeetCode 4 - Median of Two Sorted Arrays
Pattern : Binary Search on Partition + Two Sorted Arrays

Time Complexity :
O(log(min(M, N)))

- M = Number of elements in nums1.
- N = Number of elements in nums2.
- The smaller array is always selected for binary search.
- Binary search operates over the possible partition positions
  of the smaller array.
- Each iteration performs only constant-time comparisons.

Therefore, time complexity is O(log(min(M, N))).

Space Complexity :
O(1)

- Only a constant number of variables are used.
- No additional data structures are required.
- Recursive swapping uses at most one additional call frame.

Idea:
1. Ensure nums1 is the smaller array:
   - If nums1.size() > nums2.size(), recursively swap
     the arrays.
   - This guarantees that binary search operates on
     the smaller array.

2. Initialize:
   - m = nums1.size()
   - n = nums2.size()
   - low = 0
   - high = m

3. Perform binary search to find the correct partition
   in nums1.

4. Calculate the partition positions:

   partitionX = low + (high - low) / 2

   partitionY = (m + n + 1) / 2 - partitionX

   The total number of elements on the left side of both
   partitions is always equal to the required left-half size.

5. Determine the four boundary values:

   maxX = Largest element on the left side of nums1.
   minX = Smallest element on the right side of nums1.

   maxY = Largest element on the left side of nums2.
   minY = Smallest element on the right side of nums2.

   Handle partition boundaries using:
   - INT_MIN when the left partition is empty.
   - INT_MAX when the right partition is empty.

6. Check whether the partition is valid:

   maxX <= minY && maxY <= minX

   This ensures that every element on the left side
   is smaller than or equal to every element on the right side.

7. If the partition is valid:

   Case 1: Total number of elements is even
   - The median is the average of:
     Maximum element on the left side.
     Minimum element on the right side.

   - Return:
     (max(maxX, maxY) + min(minX, minY)) / 2.0

   Case 2: Total number of elements is odd
   - The extra element belongs to the left partition
     because of the +1 in the partition calculation.
   - Return max(maxX, maxY).

8. If the partition is invalid:

   Case 1: maxX > minY
   - Too many elements from nums1 are on the left.
   - Move the partition left:
     high = partitionX - 1.

   Case 2: Otherwise
   - Too few elements from nums1 are on the left.
   - Move the partition right:
     low = partitionX + 1.

9. Continue until a valid partition is found.

10. If no valid partition exists, throw an exception
    indicating invalid or unsorted input.

Key Insight:
Instead of merging both sorted arrays, find a partition
where the combined left half contains exactly half of
the total elements and all left-side elements are
less than or equal to all right-side elements.

The partition must satisfy:

max(left side of nums1) <= min(right side of nums2)

AND

max(left side of nums2) <= min(right side of nums1)

Once these conditions hold, the median can be obtained
directly from the four boundary elements.

Binary searching only the smaller array reduces the
time complexity from O(M + N) to O(log(min(M, N))).

Important Concepts:
1. Binary Search on Partition:
   Searches for the correct number of elements to take
   from the smaller array's left partition.

2. Balanced Partition:
   The left partition contains (M + N + 1) / 2 elements.
   The remaining elements belong to the right partition.

3. Partition Validity:
   Both cross-boundary comparisons must hold:
   maxX <= minY and maxY <= minX.

4. Boundary Handling:
   INT_MIN and INT_MAX act as sentinels when a partition
   reaches the beginning or end of an array.

5. Odd Total Length:
   The left partition contains one extra element.
   Its maximum is the median.

6. Even Total Length:
   The median is the average of the maximum left element
   and minimum right element.

7. Smaller Array Optimization:
   Binary searching the smaller array guarantees that
   partitionY remains within the valid range of nums2.

8. No Merging Required:
   The algorithm uses only partition boundaries rather
   than constructing a combined sorted array.

9. Sorted Input Requirement:
   Both input arrays must already be sorted in
   non-decreasing order.

Complexity Variables:
- M = Number of elements in nums1.
- N = Number of elements in nums2.
- M <= N after the initial swap.
- Binary search range: [0, M].
- Time: O(log(min(M, N))).
- Auxiliary Space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        
        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }
        
        int m = nums1.size();
        int n = nums2.size();
        int low = 0;
        int high = m;
        
        while (low <= high) {
            
            int partitionX = low + (high - low) / 2;
            int partitionY = (m + n + 1) / 2 - partitionX;
            
            int maxX = (partitionX == 0) ? INT_MIN : nums1[partitionX - 1];
            int minX = (partitionX == m) ? INT_MAX : nums1[partitionX];
            
            int maxY = (partitionY == 0) ? INT_MIN : nums2[partitionY - 1];
            int minY = (partitionY == n) ? INT_MAX : nums2[partitionY];
            
            
            if (maxX <= minY && maxY <= minX) {
                
                if ((m + n) % 2 == 0) {
                    return (max(maxX, maxY) + min(minX, minY)) / 2.0;
                } 
                
                else {
                    return max(maxX, maxY);
                }
            } 
            
            else if (maxX > minY) {
                high = partitionX - 1;
            } 
           
            else {
                low = partitionX + 1;
            }
        }
        
        throw invalid_argument("Input arrays are invalid or not sorted.");
    }
};