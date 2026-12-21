/*
------------------------------------------------------------
Problem : LeetCode 410 - Split Array Largest Sum
Pattern : Binary Search on Answer + Greedy + Feasibility Check

Time Complexity :
O(N * log(S))

- N = Number of elements in nums.
- S = Sum of all elements in nums.
- Calculating the search boundaries takes O(N).
- Binary search operates over the range [max(nums), sum(nums)].
- Each feasibility check traverses the array once, taking O(N).
- Binary search performs O(log S) iterations.

Therefore, total time complexity is O(N * log S).

Space Complexity :
O(1)

- Only a constant number of variables are used.
- No additional data structures are required.

Idea:
1. Determine the binary search boundaries:

   low = Maximum element in nums.
   high = Sum of all elements in nums.

   Explanation:
   - The largest subarray sum cannot be smaller than the
     maximum individual element.
   - In the worst case, the entire array can form one subarray,
     making the total sum the upper bound.

2. Initialize ans = high to store the minimum feasible
   maximum subarray sum found so far.

3. Perform binary search while low <= high.

4. Calculate the middle value:
   mid = low + (high - low) / 2

   Treat mid as the maximum allowed sum of any subarray.

5. Call isFeasible(nums, mid, k) to check whether the array
   can be split into at most k contiguous subarrays such that
   every subarray sum is <= mid.

6. Inside isFeasible():

   - Initialize count = 1 because at least one subarray
     is required.
   - Initialize currentSum = 0.

   Traverse the array:

   a. Add the current element to currentSum.

   b. If currentSum > maxSum:
      - The current subarray cannot accommodate this element.
      - Start a new subarray.
      - Increment count.
      - Reset currentSum = num.

   c. If count > k:
      - More than k subarrays are required.
      - The current maximum sum is not feasible.
      - Return false.

   d. If the entire array is processed without exceeding k
      subarrays, return true.

7. Update binary search based on feasibility:

   Case 1: Feasible
   - If mid can split the array into at most k subarrays:
       Store ans = mid.
       Search for a smaller maximum sum:
       high = mid - 1.

   Case 2: Not Feasible
   - If mid requires more than k subarrays:
       A larger maximum sum is required:
       low = mid + 1.

8. Continue until the search space is exhausted.

9. Return ans, which contains the minimum possible
   largest subarray sum.

Key Insight:
This problem has a monotonic feasibility property.

If a maximum allowed sum X is feasible, every larger
maximum sum is also feasible.

If X is not feasible, every smaller maximum sum is
also not feasible.

Therefore, binary search can be applied to the answer
instead of directly searching for a particular subarray.

The greedy feasibility check always fills the current
subarray as much as possible before starting a new one.
This produces the minimum number of subarrays required
for a given maximum sum.

If this minimum count is <= k, the array can be split
into exactly k non-empty subarrays as well, provided
k <= nums.size().

Important Concepts:
1. Binary Search on Answer:
   Searches for the smallest maximum subarray sum
   satisfying the feasibility condition.

2. Search Space:
   - Lower Bound: Maximum element in nums.
   - Upper Bound: Sum of all elements in nums.

3. Greedy Partitioning:
   Adds elements to the current subarray until including
   another element would exceed the allowed maximum sum.

4. Feasibility Function:
   Determines whether the array can be divided into
   at most k valid contiguous subarrays.

5. Monotonicity:
   Increasing the allowed maximum sum can never increase
   the minimum number of required subarrays.

6. At Most k vs Exactly k:
   The feasibility check uses at most k subarrays.
   Since all elements are positive and k <= N, a valid
   partition with fewer than k subarrays can be split
   further without increasing its maximum subarray sum.

7. Greedy Correctness:
   For a fixed maximum sum, taking the longest possible
   prefix for each subarray minimizes the number of
   subarrays required.

Complexity Variables:
- N = Number of elements in nums.
- S = Sum of all elements in nums.
- M = Maximum element in nums.
- Binary search range: [M, S].
- Feasibility check: O(N).
- Binary search iterations: O(log(S - M + 1)).
- Total Time: O(N * log S).
- Auxiliary Space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        int low = 0, high = 0;
        for (int num : nums) {
            low = max(low, num);
            high += num;
        }
        int ans = high;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (isFeasible(nums, mid, k)) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans;
    }
    
    bool isFeasible(vector<int>& nums, int maxSum, int k) {
        int count = 1;
        int currentSum = 0;
        for (int num : nums) {
            currentSum += num;
            if (currentSum > maxSum) {
                count++;
                currentSum = num;
                if (count > k) return false;
            }
        }
        return true;
    }
};