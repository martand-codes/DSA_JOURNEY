/*
------------------------------------------------------------
Problem : 168. Excel Sheet Column Title
Pattern : Mathematics / Base Conversion (26-Based Number System)

Time Complexity : O(log₍₂₆₎ N)
- Each iteration processes one base-26 digit.
- The column number is divided by 26 in every iteration.
- Prepending a character to the string takes O(L), where
  L is the current result length.
- Therefore, including string construction, total time
  complexity is O(log² N) in the worst case.

Space Complexity : O(log₍₂₆₎ N)
- The result string stores one character for every
  base-26 digit.
- Auxiliary space excluding the result is O(1).

Idea:
1. Initialize an empty result string.

2. While the column number is greater than zero:
   - Decrement columnNumber by 1.
   - Calculate the current character using:
       (columnNumber % 26) + 'A'
   - Prepend the calculated character to the result.
   - Divide columnNumber by 26 to process the next digit.

3. Continue until the column number becomes zero.
4. Return the generated Excel column title.

Key Insight:
Excel column numbering is a modified base-26 system
because it uses letters A-Z representing values 1-26
instead of the conventional 0-25.

Therefore, decrementing the column number before taking
the modulo is essential.

For example:
- 1  -> A
- 26 -> Z
- 27 -> AA
- 28 -> AB
- 52 -> AZ
- 701 -> ZY

Important Concepts:
- Base Conversion: Converts a decimal number into
  a 26-character representation.
- Zero-Based Adjustment: Decrementing handles the absence
  of a zero-valued digit in Excel column numbering.
- Modulo Operation: Determines the current alphabet character.
- Integer Division: Moves to the next higher-order digit.
- String Construction: Builds the column title from
  right to left conceptually.

Complexity Variables:
- N = Input column number.
- L = Number of characters in the resulting column title.

------------------------------------------------------------
*/

class Solution {
public:
    string convertToTitle(int columnNumber) {
        string res = "";

        while (columnNumber > 0) {
            columnNumber--;
            res = char((columnNumber % 26) + 'A') + res;
            columnNumber /= 26;
        }
        
        return res;        
    }
};