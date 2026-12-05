/*
------------------------------------------------------------
Problem : Number of Unique Subjects Taught by Each Teacher (LeetCode 2356)
Pattern : SQL / GROUP BY / COUNT DISTINCT / Aggregate Functions

Time Complexity :
Conceptually O(N) for scanning and grouping the Teacher table.

- N = Number of rows in the Teacher table.
- GROUP BY groups records belonging to the same teacher.
- COUNT(DISTINCT subject_id) counts unique subjects per teacher.

Space Complexity :
Depends on the database execution plan. GROUP BY and
COUNT(DISTINCT) may require additional memory for storing
intermediate groups and eliminating duplicates.

Idea:
1. Start with the Teacher table.
2. Group all records by teacher_id:

       GROUP BY teacher_id

   This creates one group for every teacher.

3. Use COUNT(DISTINCT subject_id) to calculate the number
   of unique subjects taught by each teacher.

4. DISTINCT ensures that a subject is counted only once
   per teacher, even if the teacher teaches that subject
   across multiple departments.

5. Rename the calculated count using the alias cnt.

6. Return teacher_id and the corresponding number of
   unique subjects.

Key Insight:
A teacher may have multiple records for the same subject
because the subject can be associated with different
departments.

Therefore, COUNT(subject_id) could overcount subjects.

Using COUNT(DISTINCT subject_id) ensures that every
subject contributes only once to the teacher's total.

Important SQL Concepts:
- GROUP BY teacher_id creates one group per teacher.
- COUNT() calculates the number of values in each group.
- DISTINCT eliminates duplicate subject IDs before counting.
- AS cnt assigns the required output column name.

Complexity Variables:
N = Total number of rows in the Teacher table.
T = Number of distinct teachers.
S = Number of distinct teacher-subject combinations.

Actual query performance depends on indexes, aggregation
strategy, duplicate elimination, and the execution plan.

------------------------------------------------------------
*/

-- Write your PostgreSQL query statement below
SELECT teacher_id,
COUNT(DISTINCT subject_id) as cnt
FROM Teacher
GROUP BY teacher_id;