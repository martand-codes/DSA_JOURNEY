/*
------------------------------------------------------------
Problem : LeetCode 81 - Search in Rotated Sorted Array II
Pattern : Modified Binary Search + Duplicate Handling

Time Complexity :
Average Case: O(log N)
Worst Case: O(N)

- N = Number of elements in nums.
- Normally, each iteration eliminates approximately half
  of the search space.
- When duplicates make it impossible to identify which
  half is sorted, both boundaries are reduced by one.
- In the worst case, such as an array containing identical
  elements, the algorithm may examine all N elements.

Space Complexity :
O(1)

- Only a constant number of variables are used.
- No additional data structures are required.

Idea:
1. Initialize two pointers:
   - low = 0
   - high = nums.size() - 1

2. Perform binary search while low <= high.

3. Calculate the middle index:
   mid = (low + high) / 2

4. If nums[mid] == target:
   - The target is found.
   - Return true.

5. Handle the duplicate ambiguity:

   If:
   nums[low] == nums[mid] && nums[mid] == nums[high]

   - It is impossible to determine which half is sorted.
   - Safely eliminate the duplicate boundary elements:
     low++ and high--.
   - Continue to the next iteration.

6. Identify the sorted half.

   Case 1: Left half is sorted
   - Condition: nums[low] <= nums[mid]

   Check whether the target belongs to the sorted
   left half:
   - If nums[low] <= target < nums[mid]:
       Move high = mid - 1.
   - Otherwise:
       Move low = mid + 1.

   Case 2: Right half is sorted
   - Condition: nums[low] > nums[mid]

   Check whether the target belongs to the sorted
   right half:
   - If nums[mid] < target <= nums[high]:
       Move low = mid + 1.
   - Otherwise:
       Move high = mid - 1.

7. Continue until the target is found or the search
   space becomes empty.

8. If the loop terminates without finding the target,
   return false.

Key Insight:
Unlike the previous rotated sorted array problem,
this version allows duplicate elements.

Duplicates can make it impossible to determine which
half is sorted.

For example:
nums = [1, 0, 1, 1, 1]

Here, nums[low], nums[mid], and nums[high] can all
be equal, making the sorted-half identification ambiguous.

By removing one element from both boundaries, we eliminate
the ambiguity without losing any possible occurrence
of the target.

Once the ambiguity is resolved, normal modified binary
search can be applied.

Important Concepts:
1. Modified Binary Search:
   Uses the sorted properties of a rotated array to
   eliminate half of the search space.

2. Duplicate Handling:
   When low, mid, and high contain the same value,
   shrink both boundaries because the sorted half
   cannot be identified reliably.

3. Identifying the Sorted Half:
   - nums[low] <= nums[mid]: Left half is sorted.
   - Otherwise: Right half is sorted.

4. Range Validation:
   Checks whether the target belongs to the identified
   sorted portion before deciding which side to search.

5. Worst-Case Degradation:
   Duplicate elements can prevent efficient elimination
   of half the search space, reducing binary search
   to linear time.

6. Search Result:
   Returns a boolean because the problem only requires
   determining whether the target exists, not its index.

Complexity Variables:
- N = Number of elements in nums.
- Average Time: O(log N).
- Worst-Case Time: O(N).
- Auxiliary Space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    bool search(vector<int>& nums, int target) {
        int low = 0, high = nums.size() - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (nums[mid] == target)
                return true;
            if (nums[low] == nums[mid] && nums[mid] == nums[high]) {
                low++;
                high--;
                continue;
            }
            if (nums[low] <= nums[mid]) {

                if (nums[low] <= target && target <= nums[mid])
                    high = mid - 1;
                else
                    low = mid + 1;
            }
            else {

                if (nums[mid] <= target && target <= nums[high])
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        }
        return false;
    }
};