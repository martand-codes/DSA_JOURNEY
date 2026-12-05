/*
------------------------------------------------------------
Problem : Biggest Single Number (LeetCode 619)
Pattern : SQL / GROUP BY / HAVING / COUNT / Subquery /
          MAX() / Aggregate Functions

Time Complexity :
Conceptually O(N) for scanning and grouping the MyNumbers
table, followed by finding the maximum value among the
qualifying numbers.

- N = Number of rows in the MyNumbers table.
- GROUP BY groups identical numbers together.
- HAVING filters numbers that occur exactly once.
- MAX() retrieves the largest qualifying number.

Space Complexity :
Depends on the database execution plan. GROUP BY may require
additional memory to store intermediate groups.

Idea:
1. Start by grouping the MyNumbers table by num:

       GROUP BY num

   This creates one group for every distinct number.

2. Use HAVING COUNT(num) = 1 to retain only numbers that
   appear exactly once in the table.

3. Use this filtered result as a derived table named
   single_numbers.

4. Apply MAX(num) to the derived table to retrieve the
   largest number among all numbers that occur exactly once.

5. If no number occurs exactly once, MAX() returns NULL,
   which is the required result.

Key Insight:
The problem requires finding the largest number that
appears exactly once, not simply the largest number
in the original table.

The solution separates the task into two operations:

    Step 1: Identify numbers occurring exactly once.
    Step 2: Find the maximum among those numbers.

Why GROUP BY and HAVING?
- GROUP BY num creates a separate group for every unique value.
- COUNT(num) calculates the frequency of each number.
- HAVING COUNT(num) = 1 filters groups based on frequency.

Why MAX() on a Subquery?
The inner query produces only numbers that occur exactly once.
The outer MAX() then finds the largest value from this
filtered result.

Important SQL Concepts:
- GROUP BY performs frequency-based grouping.
- HAVING filters aggregated groups.
- COUNT(num) counts non-NULL occurrences.
- A derived table allows one query's result to be used
  as the input of another query.
- MAX() returns the largest value and returns NULL when
  its input contains no non-NULL values.

Complexity Variables:
N = Total number of rows in the MyNumbers table.
D = Number of distinct numbers in the table.

Actual query performance depends on indexes, grouping,
sorting strategy, and the database execution plan.

------------------------------------------------------------
*/

SELECT MAX(num) AS num
FROM (
    SELECT num
    FROM MyNumbers
    GROUP BY num
    HAVING COUNT(num) = 1
) AS single_numbers;