/*
------------------------------------------------------------
Problem : LeetCode 33 - Search in Rotated Sorted Array
Pattern : Modified Binary Search + Rotated Sorted Array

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
   - left = 0
   - right = nums.size() - 1

2. Perform binary search while left <= right.

3. Calculate the middle index:
   mid = left + (right - left) / 2

4. If nums[mid] == target:
   - The target is found.
   - Return mid.

5. Determine which half of the array is sorted.

   Case 1: Left half is sorted
   - Condition: nums[left] <= nums[mid]

   Check whether the target lies within the sorted
   left half:
   - If nums[left] <= target < nums[mid]:
       Move right = mid - 1.
   - Otherwise:
       Move left = mid + 1.

   Case 2: Right half is sorted
   - Condition: nums[left] > nums[mid]

   Check whether the target lies within the sorted
   right half:
   - If nums[mid] < target <= nums[right]:
       Move left = mid + 1.
   - Otherwise:
       Move right = mid - 1.

6. Repeat until the target is found or the search
   space becomes empty.

7. If the loop terminates without finding the target,
   return -1.

Key Insight:
Even though the array is rotated, at least one half
of the current search space is always sorted.

By identifying the sorted half, we can determine whether
the target belongs to that range.

- If the target lies inside the sorted half, search there.
- Otherwise, eliminate that half and search the other.

This allows us to discard half of the search space in
every iteration while maintaining O(log N) complexity.

Important Concepts:
1. Modified Binary Search:
   Adapts standard binary search to work with rotated
   sorted arrays.

2. Identifying the Sorted Half:
   - nums[left] <= nums[mid] means the left half is sorted.
   - Otherwise, the right half is sorted.

3. Range Validation:
   Checks whether the target lies within the boundaries
   of the identified sorted half.

4. Boundary Conditions:
   - Left half: nums[left] <= target < nums[mid].
   - Right half: nums[mid] < target <= nums[right].

5. Inclusive Search Space:
   The condition left <= right ensures that the final
   remaining element is also checked.

6. Distinct Elements:
   The solution relies on the problem's guarantee that
   all elements are distinct, allowing the sorted half
   to be identified unambiguously.

Complexity Variables:
- N = Number of elements in nums.
- Time: O(log N).
- Auxiliary Space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size() - 1;     
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) {
                return mid;
            }
            if (nums[left] <= nums[mid]) {
                if (nums[left] <= target && target < nums[mid]) {
                    right = mid - 1; 
                } else {
                    left = mid + 1;  
                }
            } 
            else {
                if (nums[mid] < target && target <= nums[right]) {
                    left = mid + 1;  
                } else {
                    right = mid - 1; 
                }
            }
        }

        return -1;
    }
};