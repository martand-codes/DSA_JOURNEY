/*
------------------------------------------------------------
Problem : Product Sales Analysis I (LeetCode 1068)
Pattern : SQL / GROUP BY / MIN() / Subquery / Row Comparison /
          Aggregate Functions

Time Complexity :
Conceptually O(N) for identifying the first sales year of
each product and retrieving the corresponding sales records,
assuming efficient grouping and lookup operations.

- N = Number of rows in the Sales table.
- GROUP BY identifies the earliest year for each product.
- The outer query retrieves the matching sales records.

Space Complexity :
Depends on the database execution plan. GROUP BY may require
additional memory to store intermediate aggregation results.

Idea:
1. Use a subquery to identify the first year in which
   each product was sold.

       SELECT product_id, MIN(year)
       FROM Sales
       GROUP BY product_id

2. GROUP BY product_id creates one group for every product.

3. MIN(year) calculates the earliest sales year for each
   product.

4. Use tuple comparison in the outer WHERE clause:

       WHERE (product_id, year) IN (...)

   This checks whether the product_id and year combination
   exists in the result returned by the subquery.

5. Only sales records matching the earliest year of their
   respective products are retained.

6. Select the required columns:

       product_id
       year AS first_year
       quantity
       price

7. Rename year as first_year to match the expected output.

Key Insight:
The problem requires retrieving the sales information
corresponding to the first year of every product.

The solution separates the task into two steps:

    Step 1: Find the minimum sales year for each product.
    Step 2: Retrieve the sales records matching that year.

Why Tuple Comparison?
The condition:

    (product_id, year) IN (...)

compares two columns together rather than checking them
independently.

This ensures that the year belongs to the correct product.

Important SQL Concepts:
- GROUP BY product_id creates one group per product.
- MIN(year) identifies the earliest sales year.
- Tuple comparison matches multiple columns simultaneously.
- A subquery provides the first-year combinations.
- AS first_year renames the output column.

Important Observation:
A product can have multiple sales records in its first year.
The query correctly returns all matching records rather
than arbitrarily selecting only one row.

Complexity Variables:
N = Total number of rows in the Sales table.
P = Number of distinct products.

Actual query performance depends on indexes, aggregation,
query optimization, and the database execution plan.

------------------------------------------------------------
*/

-- Write your PostgreSQL query statement below
SELECT product_id, year AS first_year, quantity, price
FROM Sales
WHERE (product_id, year) IN (
    SELECT product_id, MIN(year)
    FROM Sales
    GROUP BY product_id
);
