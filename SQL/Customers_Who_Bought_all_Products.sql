/*
------------------------------------------------------------
Problem : Customers Who Bought All Products (LeetCode  relationally)
Pattern : SQL / GROUP BY / HAVING / COUNT DISTINCT /
          Scalar Subquery / Aggregate Filtering

Time Complexity :
Conceptually O(N + P), assuming efficient aggregation.

- N = Number of rows in the Customer table.
- P = Number of rows in the Product table.
- The Customer table is grouped by customer_id.
- The Product table is counted to determine the total
  number of available products.

Space Complexity :
Depends on the database execution plan. GROUP BY and
COUNT(DISTINCT) may require additional memory for
intermediate aggregation.

Idea:
1. Group the Customer table by customer_id:

       GROUP BY customer_id

   This creates one group for every customer.

2. For each customer, calculate the number of unique
   products they have purchased:

       COUNT(DISTINCT product_key)

   DISTINCT prevents duplicate purchases of the same
   product from being counted multiple times.

3. Calculate the total number of products available using
   a scalar subquery:

       (SELECT COUNT(*) FROM Product)

4. Use the HAVING clause to retain only customers whose
   distinct purchased product count equals the total
   number of products:

       HAVING COUNT(DISTINCT product_key) =
              (SELECT COUNT(*) FROM Product)

5. Return the customer_id of every qualifying customer.

Key Insight:
A customer has purchased all available products if and
only if their number of distinct purchased products equals
the total number of products in the Product table.

The comparison works because product_key references
products from the Product table.

Why HAVING instead of WHERE?
- WHERE filters individual rows before grouping.
- HAVING filters groups after aggregate calculations.

Since COUNT(DISTINCT product_key) is an aggregate
expression, HAVING is required.

Why COUNT(DISTINCT)?
A customer may purchase the same product multiple times.
Counting distinct product keys ensures each product
contributes only once to the final count.

Important SQL Concepts:
- GROUP BY customer_id creates one group per customer.
- COUNT(DISTINCT ...) counts unique purchased products.
- Scalar subquery calculates the total available products.
- HAVING filters groups based on aggregate conditions.

Complexity Variables:
N = Number of rows in the Customer table.
P = Number of rows in the Product table.

Actual query performance depends on indexes, aggregation
strategy, database statistics, and the execution plan.

------------------------------------------------------------
*/

SELECT customer_id
FROM Customer
GROUP BY customer_id
HAVING COUNT(DISTINCT product_key) = (SELECT COUNT(*) FROM Product);