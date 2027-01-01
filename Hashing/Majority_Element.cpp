/*
------------------------------------------------------------
Problem : 169. Majority Element
Pattern : Hashing / Frequency Counting / Moore's Voting Algorithm

Time Complexity :

Hashing Approach:
O(N) average time.
- First traversal counts the frequency of every element.
- Second traversal checks which element appears more than N/2 times.

Moore's Voting Algorithm:
O(N) time.
- A single traversal is sufficient.

Space Complexity :

Hashing Approach:
O(N) in the worst case when all elements are distinct.

Moore's Voting Algorithm:
O(1) auxiliary space.

Idea:

Hashing Approach:
1. Initialize an unordered_map to store each element and
   its corresponding frequency.
2. Traverse the input array:
   - Increment the frequency of every encountered element
     using m[nums[i]]++.
   - C++ automatically initializes a missing integer key
     to 0 before incrementing it.
3. Traverse the map:
   - Check whether the frequency of an element is greater
     than N/2.
   - If found, return that element.
4. Return 0 if no majority element is found.

Moore's Voting Algorithm:
1. Initialize:
   - ans = 0 to store the potential majority element.
   - freq = 0 to maintain the voting count.
2. Traverse the array:
   - If freq == 0, select the current element as the
     new candidate.
   - If the current element equals the candidate,
     increment the frequency.
   - Otherwise, decrement the frequency.
3. Return the final candidate.

Key Insight:
A majority element appears more than N/2 times.

Moore's Voting Algorithm works by cancelling out different
elements against each other. Since the majority element
appears more than all other elements combined, it cannot
be completely eliminated.

The hashing approach explicitly counts every element,
whereas Moore's Voting Algorithm identifies the candidate
without storing frequencies.

Important Concepts:
1. Frequency Counting:
   unordered_map stores the occurrence count of each
   distinct element.

2. Automatic Key Initialization:
   m[nums[i]]++ creates a missing key with a default
   integer value of 0 before incrementing it.

3. Moore's Voting Algorithm:
   Maintains a candidate and a frequency counter.
   Different elements cancel each other out.

4. Constant Space Optimization:
   Moore's Voting Algorithm requires only two variables
   regardless of the input size.

5. Problem Guarantee:
   LeetCode guarantees that a majority element exists.
   Therefore, Moore's Voting Algorithm can return its
   final candidate without a verification pass.

Complexity Variables:
- N: Number of elements in the input array.
- K: Number of distinct elements.
- Hashing time: O(N) average.
- Hashing space: O(K), with O(N) worst case.
- Moore's Voting time: O(N).
- Moore's Voting auxiliary space: O(1).

Important Implementation Note:
The commented Moore's Voting implementation contains a
small logical issue:

When freq == 0, the candidate is assigned and freq is
set to 1. The following independent if statement then
increments freq again because ans == nums[i].

This does not change the final majority candidate, but
the frequency counter is initialized inconsistently.

A cleaner implementation uses else if:

if (freq == 0) {
    ans = nums[i];
}
if (ans == nums[i]) {
    freq++;
} else {
    freq--;
}

Alternatively, use an else branch after selecting the
candidate to avoid processing the same element twice.

If the problem does not guarantee that a majority element
exists, verify the final candidate with a second traversal.

------------------------------------------------------------
*/

/*

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        // Moore's Voting Algorithm

        int n = nums.size();
        int ans = 0;
        int freq = 0;
        for (int i = 0; i < n; i++){
            if (freq == 0){
                ans = nums[i];
                freq = 1; // We should increase the count
            }
            if (ans == nums[i]){
                freq++;
            }
            else{
                freq--;
            }
        }
        return ans;
    }
};

*/

// Solved Using Hashing

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        unordered_map<int, int> m; // Storing Element And Frequency

        for(int i = 0; i < nums.size(); i++) {
           /* if(m.count(nums[i])) {
                m[nums[i]]++; //If already Present Increase the Frequency
            } else {
                m[nums[i]] = 1; // If not initilize it by 1
            }
        }
        */ // Cpp Handles the keys Automatically
            m[nums[i]]++;
        }
        for(pair<int, int> p : m) {
            if (p.second > nums.size() / 2) {
                return p.first;
            }
        }
        return 0;
    }
};

