/*
Problem : Maximum Subarray (LeetCode 53)
Algorithm : Kadane's Algorithm
Pattern : Dynamic Programming / Greedy
Time Complexity : O(n)
Space Complexity : O(1)

Idea:
- Traverse the array while maintaining the maximum
  subarray sum ending at the current index.
- At each element, decide whether to:
    1. Extend the previous subarray, or
    2. Start a new subarray from the current element.
- Keep track of the overall maximum sum.

Transition:
currSum = max(nums[i], currSum + nums[i])

Key Insight:
If extending the previous subarray is worse than
starting fresh, begin a new subarray.
*/

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n = nums.size();
        int answerSum = INT_MIN;
        int currentSum = 0;
        for(int i = 0; i < n; i++) {
            // Let's get Greedy
            currentSum = max(nums[i], currentSum + nums[i]);
            answerSum = max(currentSum, answerSum);
        }
        return answerSum;
    }
};