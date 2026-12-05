/*
------------------------------------------------------------
Problem : The Number of Followers (LeetCode 1729)
Pattern : SQL / GROUP BY / COUNT / Aggregate Functions /
          ORDER BY

Time Complexity :
Conceptually O(N) for scanning and grouping the Followers
table, followed by sorting the grouped results by user_id.

- N = Number of rows in the Followers table.
- GROUP BY groups all follower records belonging to the
  same user.
- COUNT() calculates the number of followers per user.
- ORDER BY sorts the final results by user_id.

Space Complexity :
Depends on the database execution plan. GROUP BY may require
memory for intermediate aggregation, while ORDER BY may
require additional sorting space.

Idea:
1. Start with the Followers table.
2. Group all records by user_id:

       GROUP BY user_id

   This creates one group for every user who has followers.

3. Use COUNT(user_id) to count the number of records
   belonging to each user.

   Since each row represents a follower relationship,
   counting user_id gives the total number of followers
   for that user.

4. Rename the aggregated count using the alias:

       followerS_count

5. Use ORDER BY user_id ASC to sort the results in
   ascending order of user_id.

6. Return user_id and the corresponding follower count.

Key Insight:
Each row in the Followers table represents a relationship
between a user and one of their followers.

Therefore, grouping by user_id and counting the rows
in each group directly gives the number of followers
for every user.

Important SQL Concepts:
- GROUP BY user_id creates one group per user.
- COUNT(user_id) counts the follower records in each group.
- ORDER BY user_id ASC sorts the final output.
- Aggregate functions produce one result per group.

Why DISTINCT Is Unnecessary:
GROUP BY user_id already guarantees one output row
per user_id.

Therefore, SELECT DISTINCT user_id is redundant and
can be removed without changing the result.

Complexity Variables:
N = Total number of rows in the Followers table.
U = Number of distinct user_id values.

Actual query performance depends on indexes, aggregation,
sorting strategy, and the database execution plan.

------------------------------------------------------------
*/

-- Write your PostgreSQL query statement below
SELECT DISTINCT user_id,
COUNT(user_id) as followerS_count
FROM Followers
GROUP BY user_id
ORDER BY user_id ASC;