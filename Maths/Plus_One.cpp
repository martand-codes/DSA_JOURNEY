/*
------------------------------------------------------------
Problem : 66. Plus One
Pattern : Array Manipulation / Carry Propagation

Time Complexity :
O(N), where N is the number of digits.
In the worst case, every digit is traversed when all digits
are 9.

Space Complexity :
O(N) in the worst case when an additional result vector is
created. O(1) auxiliary space otherwise.

Idea:
1. Start traversing the digits array from the last index
   because the least significant digit is at the end.
2. For each digit:
   - If the digit is less than 9, increment it by 1 and
     immediately return the modified array.
   - If the digit is 9, set it to 0 because adding one
     produces a carry to the previous digit.
3. Continue moving left while carry propagation is required.
4. If the loop finishes, every digit was 9 and has become 0.
5. Create a new vector of size N + 1, initialized with 0.
6. Set the first element to 1 and return it.

Key Insight:
Adding one only requires modifying digits from right to left.
The carry continues propagating only while the current digit
is 9.

If all digits are 9, the result requires one additional digit.

Example:
Input  : [9, 9, 9]
Output : [1, 0, 0, 0]

Important Concepts:
1. Carry Propagation:
   A digit equal to 9 becomes 0, and the carry moves to
   the next digit on the left.

2. In-Place Modification:
   The input vector is modified directly whenever an existing
   digit can absorb the increment.

3. Early Return:
   Once a digit less than 9 is incremented, no further
   carry propagation is necessary.

4. Edge Case:
   When all digits are 9, a new vector of size N + 1 is
   required to represent the result.

Complexity Variables:
- N: Number of digits in the input array.
- Worst-case traversal: N digits.
- Additional result storage: N + 1 elements only when
  all digits are 9.

------------------------------------------------------------
*/

class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        int n = digits.size();
        for (int i = n - 1; i >= 0; i--) {
            if (digits[i] < 9) {
                digits[i]++;
                return digits;
            }

            digits[i] = 0;
        }
        vector<int> res(n + 1, 0);

        res[0] = 1;
        
        return res;
    }
};