/*
------------------------------------------------------------
Problem : 13. Roman to Integer
Pattern : String Traversal / Lookup Table / Conditional Arithmetic

Time Complexity :
O(N), where N is the length of the Roman numeral string.
Each character is processed exactly once.

Space Complexity :
O(1), because the lookup array has a fixed size of 128
regardless of the input length.

Idea:
1. Initialize an integer array of size 128 to store the
   integer value corresponding to each Roman numeral character.
2. Assign values to the valid Roman symbols:
   - I = 1
   - V = 5
   - X = 10
   - L = 50
   - C = 100
   - D = 500
   - M = 1000
3. Initialize total to 0 and traverse the input string.
4. For every character:
   - Compare its value with the value of the next character.
   - If the current value is smaller than the next value,
     subtract the current value from total.
   - Otherwise, add the current value to total.
5. Return total after processing all characters.

Key Insight:
Roman numerals use subtraction when a smaller-valued symbol
appears before a larger-valued symbol.

For example:
IV = 5 - 1 = 4
IX = 10 - 1 = 9

By subtracting the smaller value instead of adding it,
the algorithm handles both additive and subtractive notation
in a single left-to-right traversal.

Important Concepts:
1. Lookup Table:
   A fixed-size array provides O(1) access to the integer
   value of each Roman numeral character.

2. Subtractive Notation:
   If roman[s[i]] < roman[s[i + 1]], subtract the current
   character's value.

3. Boundary Checking:
   The condition i < n - 1 ensures that the next character
   is accessed only when it exists.

4. Single-Pass Traversal:
   Every character is processed once without requiring
   additional string transformations.

Complexity Variables:
- N: Length of the input Roman numeral string.
- Lookup array size: 128, which is constant.
- Each iteration performs constant-time array lookups
  and arithmetic operations.

------------------------------------------------------------
*/


class Solution {
public:
    int romanToInt(string s) {
        int roman[128] = {0}; 
        roman['I'] = 1;
        roman['V'] = 5;
        roman['X'] = 10;
        roman['L'] = 50;
        roman['C'] = 100;
        roman['D'] = 500;
        roman['M'] = 1000;
        
        int total = 0;
        int n = s.length();
        
        for (int i = 0; i < n; ++i) {
            if (i < n - 1 && roman[s[i]] < roman[s[i + 1]]) {
                total -= roman[s[i]];
            } 
            else {
                total += roman[s[i]];
            }
        }
        
        return total;
    }
};