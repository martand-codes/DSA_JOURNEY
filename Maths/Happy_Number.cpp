/*
------------------------------------------------------------
Problem : 202. Happy Number
Pattern : Hash Set / Cycle Detection / Digit Manipulation

Time Complexity :
O(log N) per transformation, with O(log N) transformations in
the bounded sequence.
Overall: O(log² N) time.

Space Complexity :
O(log N) for storing the previously visited numbers.

Idea:
1. Initialize an unordered_set to keep track of numbers that
   have already appeared in the sequence.
2. Continue the process while the current number has not been
   visited before.
3. Insert the current number into the set.
4. Calculate the next number by:
   - Extracting each digit using n % 10.
   - Squaring the digit.
   - Adding its square to the result.
   - Removing the last digit using n / 10.
5. Replace the current number with the calculated sum.
6. If the new number becomes 1, return true because the
   original number is happy.
7. If a previously visited number appears again, a cycle
   has been detected. Return false.

Key Insight:
A happy number eventually reaches 1 when repeatedly replacing
it with the sum of the squares of its digits.

An unhappy number eventually enters a cycle that does not
contain 1. Using an unordered_set helps detect this cycle
without repeating the same calculations indefinitely.

Important Concepts:
1. Cycle Detection:
   Store previously encountered numbers in an unordered_set.
   Encountering an existing number means the sequence has
   entered a cycle.

2. Digit Extraction:
   n % 10 extracts the last digit, while n / 10 removes it.

3. Digit Square Sum:
   Each transformation calculates:
   nextNumber = Σ (digit × digit)

4. Early Termination:
   Return true immediately when the transformed number
   becomes 1.

Complexity Variables:
- N: Initial input number.
- Each transformation processes O(log N) digits.
- The sequence eventually becomes bounded because the
  sum of squared digits is significantly smaller for
  sufficiently large numbers.
- The number of distinct visited values is O(log N).

------------------------------------------------------------
*/

class Solution {
public:
    bool isHappy(int n) {
        unordered_set<int> visit;
        
        while (visit.find(n) == visit.end()) {
            visit.insert(n);
            n = getNextNumber(n);
            if (n == 1) {
                return true;
            }
        }
        
        return false;
    }

private:
    int getNextNumber(int n) {
        int output = 0;
        
        while (n > 0) {
            int digit = n % 10;
            output += digit * digit;
            n = n / 10;
        }
        
        return output;
    }
};