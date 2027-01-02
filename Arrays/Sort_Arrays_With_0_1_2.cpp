/*
------------------------------------------------------------
Problem : Sort an Array of 0s, 1s and 2s
Pattern : Dutch National Flag Algorithm / Three Pointers

Time Complexity :
O(N), where N is the number of elements.
Each element is processed at most a constant number of times.

Space Complexity :
O(1), because sorting is performed in-place using three pointers.

Idea:
1. Initialize three pointers:
   - low = 0: Position where the next 0 should be placed.
   - mid = 0: Current element being processed.
   - high = N - 1: Position where the next 2 should be placed.

2. Continue processing while mid <= high.

3. If nums[mid] == 0:
   - Swap nums[low] and nums[mid].
   - Increment both low and mid.
   - This places 0 in the left partition.

4. If nums[mid] == 1:
   - Increment mid.
   - The element is already in its correct middle partition.

5. If nums[mid] == 2:
   - Swap nums[mid] and nums[high].
   - Decrement high.
   - Do not increment mid because the swapped element
     has not been examined yet.

6. Repeat until mid crosses high.
   The array is now sorted in the order:
   0s -> 1s -> 2s.

Key Insight:
The Dutch National Flag Algorithm divides the array into
three regions using three pointers.

At every iteration:
- [0, low - 1] contains only 0s.
- [low, mid - 1] contains only 1s.
- [mid, high] contains unprocessed elements.
- [high + 1, N - 1] contains only 2s.

By maintaining these regions and processing the middle
element, the algorithm sorts the array in a single pass
without using extra storage.

Important Concepts:
1. Three-Pointer Technique:
   low, mid and high maintain the boundaries of the
   three partitions.

2. In-Place Sorting:
   Elements are rearranged using swap operations without
   creating another array.

3. Unprocessed Element:
   When 2 is encountered, the element swapped from the
   high position must be checked before moving mid forward.

4. Loop Invariant:
   The four regions maintain their required properties
   throughout the algorithm.

5. Single-Pass Sorting:
   Every element is classified as 0, 1 or 2 and placed
   into its corresponding partition.

Complexity Variables:
- N: Number of elements in the input array.
- Each iteration either increments mid or decrements high.
- Total pointer movements: O(N).
- Auxiliary space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    void sortZeroOneTwo(vector<int>& nums) {
        sort(nums.begin(), nums.end());
    }
};


// Dutch 3 pointers
class Solution {
public:
    void sortZeroOneTwo(vector<int>& nums) {
        int low = 0;
        int mid = 0;;
        int high = nums.size() - 1;

        while(mid <= high) {
            if(nums[mid] == 0) {
                swap(nums[low], nums[mid]);
                low++;
                mid++;
            } else if(nums[mid] == 1) {
                mid++;
            } else {
                swap(nums[mid], nums[high]);
                high--;
            }
        }
    }
};