/*
------------------------------------------------------------
Problem : LeetCode 1095 - Find in Mountain Array
Pattern : Binary Search + Peak Finding + Modified Binary Search

Time Complexity :
O(log N)

- N = Length of the MountainArray.
- Finding the peak index takes O(log N) API calls.
- Binary searching the increasing portion takes O(log N).
- Binary searching the decreasing portion takes O(log N).
- Total complexity is O(log N).

Space Complexity :
O(1)

- Only a constant number of variables are used.
- No additional data structures are required.

Idea:
1. Get the length of the MountainArray using length().

2. Find the peak index using findPeakIndex():
   - A mountain array first increases and then decreases.
   - Search between indices 1 and length - 2 because the
     peak cannot be at either endpoint.

3. Inside findPeakIndex():

   - Calculate mid = low + (high - low) / 2.
   - Compare mountainArr.get(mid) with
     mountainArr.get(mid + 1).

   Case 1: mountainArr.get(mid) < mountainArr.get(mid + 1)
   - The array is still increasing.
   - The peak must be to the right.
   - Update low = mid + 1.

   Case 2: Otherwise
   - The peak is at mid or to its left.
   - Update high = mid.

   - Continue until low == high.
   - Return low as the peak index.

4. Search the increasing portion first:
   - Search indices [0, peakIndex].
   - Use binary search in ascending order.
   - Store the candidate index in increasingIndex.

5. Check whether the target exists at increasingIndex:
   - If mountainArr.get(increasingIndex) == target,
     return increasingIndex immediately.

   This ensures the smallest valid index is returned
   when the target appears on both sides of the peak.

6. If the target is not found in the increasing portion,
   search the decreasing portion:
   - Search indices [peakIndex + 1, length - 1].
   - Use binary search in descending order.
   - Store the candidate index in decreasingIndex.

7. Check whether the target exists at decreasingIndex:
   - If mountainArr.get(decreasingIndex) == target,
     return decreasingIndex.

8. If neither portion contains the target, return -1.

Binary Search Helper:
1. The reversed parameter determines the sorting order.

2. For the increasing portion (reversed = false):
   - If mountainArr.get(mid) < target:
       low = mid + 1.
   - Otherwise:
       high = mid.

3. For the decreasing portion (reversed = true):
   - If mountainArr.get(mid) > target:
       low = mid + 1.
   - Otherwise:
       high = mid.

4. Both versions use a lower-bound style binary search
   to find the candidate position.

Key Insight:
A mountain array consists of two individually sorted portions:

- Increasing portion: [0, peakIndex]
- Decreasing portion: [peakIndex + 1, N - 1]

Instead of searching the entire mountain array linearly,
first identify the peak using binary search.

Then perform binary search independently on both portions,
reversing the comparison logic for the decreasing portion.

Searching the increasing portion first is important because
the problem requires returning the minimum index if the
target occurs more than once.

Important Concepts:
1. Mountain Array:
   An array that strictly increases up to a peak and then
   strictly decreases.

2. Peak Finding:
   Comparing mid with mid + 1 determines whether the peak
   lies to the left or right.

3. Binary Search on Increasing Array:
   Uses standard ascending-order binary search logic.

4. Binary Search on Decreasing Array:
   Reverses the comparison conditions to handle descending
   order.

5. Lower-Bound Search:
   Finds the first position where the target could exist,
   allowing the candidate to be verified afterward.

6. API-Based Array Access:
   MountainArray.get(index) is used instead of direct
   array access.

7. Smallest Index Requirement:
   Searching the increasing portion first ensures that
   an earlier occurrence is returned before checking
   the decreasing portion.

Complexity Variables:
- N = Length of the MountainArray.
- Peak finding: O(log N).
- Increasing portion search: O(log N).
- Decreasing portion search: O(log N).
- Total API calls: O(log N).
- Auxiliary Space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    int findInMountainArray(int target, MountainArray &mountainArr) {
        int length = mountainArr.length();
        int peakIndex = findPeakIndex(1, length - 2, mountainArr);
        int increasingIndex = binarySearch(0, peakIndex, target, mountainArr, false);
        if (mountainArr.get(increasingIndex) == target) 
            return increasingIndex;
        int decreasingIndex = binarySearch(peakIndex + 1, length - 1, target, mountainArr, true);
        if (mountainArr.get(decreasingIndex) == target) 
            return decreasingIndex; 

        return -1;  
    }

    int findPeakIndex(int low, int high, MountainArray &mountainArr) {
        while (low != high) {
            int mid = low + (high - low) / 2;
            if (mountainArr.get(mid) < mountainArr.get(mid + 1)) {
                low = mid + 1; 
            } else {
                high = mid; 
            }
        }
        return low; 
    }

    int binarySearch(int low, int high, int target, MountainArray &mountainArr, bool reversed) {
        while (low != high) {
            int mid = low + (high - low) / 2;
            if (reversed) {
                if (mountainArr.get(mid) > target)
                    low = mid + 1; 
                else
                    high = mid; 
            } else {
                if (mountainArr.get(mid) < target)
                    low = mid + 1; 
                else
                    high = mid; 
            }
        }
        return low; 
    }
};