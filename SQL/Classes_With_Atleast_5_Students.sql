/*
------------------------------------------------------------
Problem : Classes More Than 5 Students (LeetCode 596)
Pattern : SQL / GROUP BY / HAVING / COUNT / Aggregate Filtering

Time Complexity :
Conceptually O(N) for scanning and grouping the Courses table.

- N = Number of rows in the Courses table.
- GROUP BY groups records belonging to the same class.
- COUNT() calculates the number of students in each class.
- HAVING filters classes based on their student count.

Space Complexity :
Depends on the database execution plan. GROUP BY may require
additional memory to store intermediate groups and aggregates.

Idea:
1. Start with the Courses table.
2. Group all records by class:

       GROUP BY class

   This creates one group for every distinct class.

3. Use COUNT(class) to calculate the number of records
   belonging to each class.

   Since each row represents a student enrolled in a class,
   COUNT(class) gives the number of students in that class.

4. Apply the HAVING condition:

       HAVING COUNT(class) >= 5

   This retains only classes having at least five students.

5. Return the class names satisfying the condition.

Key Insight:
The problem requires identifying classes with at least
five students.

Since multiple rows can contain the same class name,
GROUP BY combines those rows into a single group, and
COUNT() determines the number of students in each group.

Why HAVING instead of WHERE?
- WHERE filters individual rows before grouping.
- HAVING filters groups after aggregate calculations.

Since COUNT(class) is an aggregate expression, HAVING
is required to filter classes based on their student count.

Important SQL Concepts:
- GROUP BY class creates one group per class.
- COUNT(class) counts non-NULL class values in each group.
- HAVING filters groups using aggregate conditions.
- >= 5 includes classes with exactly five or more students.

Complexity Variables:
N = Total number of rows in the Courses table.
C = Number of distinct classes.

Actual query performance depends on indexes, aggregation
strategy, database statistics, and the execution plan.

------------------------------------------------------------
*/

-- Write your PostgreSQL query statement below
SELECT class
FROM Courses
GROUP BY class
HAVING COUNT(class) >= 5;