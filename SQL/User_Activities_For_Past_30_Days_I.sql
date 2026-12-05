/*
------------------------------------------------------------
Problem : User Activity for the Past 30 Days I (LeetCode 1141)
Pattern : SQL / Date Filtering / INTERVAL Arithmetic /
          COUNT DISTINCT / GROUP BY / Aggregate Functions

Time Complexity :
Conceptually O(N) for scanning the Activity table and
calculating the distinct active users for each qualifying day.

- N = Number of rows in the Activity table.
- WHERE filters records within the specified 30-day period.
- GROUP BY groups records by activity_date.
- COUNT(DISTINCT user_id) counts unique users per day.

Space Complexity :
Depends on the database execution plan. GROUP BY and
COUNT(DISTINCT) may require additional memory for
intermediate aggregation and duplicate elimination.

Idea:
1. Filter activity records to include only the 30-day
   period ending on 2019-07-27.

2. Calculate the beginning of the date range using:

       '2019-07-27'::DATE - INTERVAL '29 DAYS'

   This produces 2019-06-28.

3. Use BETWEEN to include both boundary dates:

       activity_date BETWEEN start_date AND end_date

   Since BETWEEN is inclusive, the range contains exactly
   30 calendar dates:

       2019-06-28 to 2019-07-27

4. Group the filtered records by activity_date:

       GROUP BY activity_date

   This creates one group for every date with activity.

5. Use COUNT(DISTINCT user_id) to count the number of
   unique users active on each day.

   DISTINCT ensures that a user is counted only once per
   day, even if they perform multiple activities.

6. Rename activity_date as day and the distinct user
   count as active_users.

7. Return the daily active-user count for every date
   having at least one activity record in the period.

Key Insight:
The problem asks for the number of distinct users active
on each day within a specific 30-day window.

Two important operations solve this:

    Date Filtering:
    Restrict records to the required 30-day period.

    Distinct Aggregation:
    Count each user only once per activity_date.

Why INTERVAL '29 DAYS'?
The date range includes both the starting date and ending
date.

Therefore:

    29 days difference + 1 inclusive starting day
    = 30 calendar dates

Why COUNT(DISTINCT user_id)?
A user may perform multiple activities on the same day.
COUNT(DISTINCT) prevents duplicate user IDs from increasing
the daily active-user count.

Important PostgreSQL Concepts:
- ::DATE explicitly casts a string to a date.
- INTERVAL represents a duration of time.
- BETWEEN includes both boundary values.
- COUNT(DISTINCT ...) counts unique users.
- GROUP BY activity_date produces daily aggregates.

Complexity Variables:
N = Total number of rows in the Activity table.
D = Number of distinct activity dates in the filtered range.

Actual query performance depends on indexes, filtering,
aggregation strategy, and the database execution plan.

------------------------------------------------------------
*/

-- Write your PostgreSQL query statement below
SELECT activity_date AS day,
COUNT(DISTINCT(user_id)) AS active_users  FROM Activity 
WHERE activity_date BETWEEN '2019-07-27'::DATE - INTERVAL '29 DAYS' AND '2019-07-27'::DATE
GROUP BY activity_date;