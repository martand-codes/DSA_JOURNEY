/*
------------------------------------------------------------
Problem : LeetCode 153 - Find Minimum in Rotated Sorted Array
Pattern : Binary Search + Rotated Sorted Array

Time Complexity :
O(log N)

- N = Number of elements in nums.
- Each iteration eliminates approximately half of the
  remaining search space.
- Therefore, binary search takes O(log N) time.

Space Complexity :
O(1)

- Only a constant number of variables are used.
- No additional data structures are required.

Idea:
1. Initialize two pointers:
   - l = 0
   - r = nums.size() - 1

2. Perform binary search while l < r.

3. Calculate the middle index:
   mid = (l + r) / 2

4. Compare nums[mid] with nums[r]:

   Case 1: nums[mid] < nums[r]
   - The right portion is sorted.
   - The minimum element cannot be in the portion after mid.
   - Therefore, update r = mid.

   Case 2: nums[mid] >= nums[r]
   - The minimum element must be in the portion after mid.
   - Therefore, update l = mid + 1.

5. Continue until l == r.

6. At this point, both pointers indicate the minimum
   element's index.

7. Return nums[l].

Key Insight:
A rotated sorted array consists of two sorted portions,
and the minimum element is located at the rotation point.

Comparing nums[mid] with nums[r] helps determine which
portion contains the minimum.

- If nums[mid] < nums[r], the minimum is at mid or to
  its left.
- Otherwise, the minimum is strictly to the right of mid.

The search space is reduced by approximately half in
every iteration, giving O(log N) complexity.

Important Concepts:
1. Modified Binary Search:
   Uses the sorted properties of a rotated array instead
   of searching through every element.

2. Search Space Reduction:
   Eliminates the half that cannot contain the minimum.

3. Inclusive Right Boundary:
   When nums[mid] < nums[r], mid itself could be the
   minimum, so r = mid instead of mid - 1.

4. Loop Condition:
   l < r ensures the search continues until exactly one
   candidate index remains.

5. No Duplicate Elements:
   This solution relies on the problem's guarantee that
   all elements are distinct. With duplicates, the
   comparison may become ambiguous.

Complexity Variables:
- N = Number of elements in nums.
- Time: O(log N).
- Auxiliary Space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    int findMin(vector<int>& nums) {

        int l = 0;
        int r = nums.size() - 1;
        int mid;
        while(l < r){
          mid = (l+r) / 2;
          if(nums[mid] < nums[r]){
            r = mid;
          }
          else{
            l = mid + 1;
          }
        }

        return nums[l];
    }
};