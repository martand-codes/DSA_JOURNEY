/*
------------------------------------------------------------
Problem : 1071. Greatest Common Divisor of Strings
Pattern : Mathematics / String Manipulation / GCD

Time Complexity : O(N + M)
- Concatenating str1 + str2 and str2 + str1 takes O(N + M).
- Comparing the concatenated strings takes O(N + M).
- Calculating the GCD of the two string lengths using
  Euclid's algorithm takes O(log(min(N, M))).
- Extracting the prefix takes O(min(N, M)).

Space Complexity : O(N + M)
- Temporary concatenated strings require O(N + M) space.
- The resulting substring requires O(min(N, M)) space.

Idea:
1. Check whether concatenating the two strings in different
   orders produces identical results:

       str1 + str2 == str2 + str1

2. If they are not equal:
   - No common string can construct both input strings
     by repeated concatenation.
   - Return an empty string.

3. If they are equal:
   - Calculate the GCD of the lengths of both strings
     using the mathematical GCD function.
   - Extract the prefix of str1 having that GCD length.
   - Return this prefix as the greatest common divisor
     string.

Key Insight:
If two strings are constructed by repeating the same
base string, concatenating them in either order must
produce identical results.

Once this condition is satisfied, the longest possible
common repeating string must have a length equal to
the GCD of the two input string lengths.

Important Concepts:
- String Concatenation: Checks whether both strings
  follow the same repeating pattern.
- Euclidean Algorithm: Calculates the GCD of two lengths.
- GCD of Strings: Finds the longest string that can
  repeatedly construct both input strings.
- Prefix Extraction: Retrieves the common base string.
- Mathematical Property: If a common divisor string exists,
  both input strings are powers of that same string.

Complexity Variables:
- N = Length of str1.
- M = Length of str2.

------------------------------------------------------------
*/

class Solution {
public:
    string gcdOfStrings(string str1, string str2) {
        return (str1 + str2 == str2 + str1)? 
        str1.substr(0, gcd(size(str1),size(str2))): "";
    }
};