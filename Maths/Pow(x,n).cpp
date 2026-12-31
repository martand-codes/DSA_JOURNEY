/*
------------------------------------------------------------
Problem : 50. Pow(x, n)
Pattern : Divide and Conquer / Binary Exponentiation / Recursion

Time Complexity :
O(log N), where N is the absolute value of the exponent.
The exponent is divided by 2 during every recursive call.

Space Complexity :
O(log N) due to the recursive call stack.

Idea:
1. Implement the power calculation using recursion and
   divide and conquer.
2. Base Case:
   - If n == 0, return 1 because any non-zero number
     raised to the power 0 is 1.
3. Handle Negative Exponents:
   - If n is negative, calculate the reciprocal:
     1 / myPow(x, -n).
4. Divide:
   - Recursively calculate the power of half the exponent:
     halfPow = myPow(x, n / 2).
5. Conquer:
   - Square the result:
     halfPowSqr = halfPow * halfPow.
6. Handle Odd Exponents:
   - If n is odd, multiply the squared result by x.
   - Otherwise, return the squared result directly.
7. Return the final calculated power.

Key Insight:
Instead of multiplying x by itself N times, divide the
exponent by 2 in every recursive call.

Mathematical Property:
x^n = (x^(n/2))²                 if n is even
x^n = x * (x^(n/2))²             if n is odd

For negative exponents:
x^(-n) = 1 / x^n

This reduces the number of recursive calls from O(N)
to O(log N).

Important Concepts:
1. Divide and Conquer:
   Break the original exponent into smaller subproblems
   by repeatedly dividing it by 2.

2. Binary Exponentiation:
   Uses the binary representation of the exponent to
   calculate powers efficiently.

3. Negative Exponent Handling:
   A negative exponent represents the reciprocal of
   the corresponding positive power.

4. Long Long for Exponent:
   Using long long prevents overflow when negating INT_MIN
   (which cannot be represented as a positive int).

5. Intermediate Result:
   Store the recursive result in a double before squaring
   to preserve floating-point precision.

Complexity Variables:
- N: Absolute value of the exponent.
- Recursive depth: O(log N).
- Each recursive call performs constant-time arithmetic.

Important Implementation Note:
The optimized implementation uses long long for n, which
safely handles the minimum 32-bit integer exponent.

The commented simple recursion approach has O(N) time
complexity and O(N) recursion stack space. Its expression
-n can overflow when n is INT_MIN because n is an int.

The optimized divide-and-conquer implementation avoids
that issue by using long long.

------------------------------------------------------------
*/

// Simple Recursion Approach:

/*

class Solution {
public:
    double myPow(double x, int n) {

        // We have to multiply x like n times 
        
        // Base Case

        if (n == 0 ) {
            return 1;
        }
        
        // For Handling -ve Power
        if(n < 0){
            return 1 / myPow(x, -n);
        }

        // Recursion

        return x * myPow(x, n-1);
    }
};

*/

// Using Divide and Conquer

class Solution {
public:
    double myPow(double x, long long n) {
        
        // Base Case: 
        
        if (n == 0) {
            return 1;
        }

        // Edge Case:

        if (n < 0) {
            return 1 / myPow(x, -n);
        }
        // Dividing

        double halfPow = myPow(x, n/2);
        double halfPowSqr = halfPow * halfPow;  // Use Double otherwise the Test Case of Decimal would fail

        // Conquering

        if (n % 2 != 0) {  // For Odd Power
            return x * halfPowSqr;
        }

        return halfPowSqr;
    }

};