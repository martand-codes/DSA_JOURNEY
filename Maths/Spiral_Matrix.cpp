/*
------------------------------------------------------------
Problem : 54. Spiral Matrix
Pattern : Matrix / Simulation / Directional Traversal

Time Complexity : O(M * N)
- The algorithm visits every matrix element exactly once.
- Each iteration performs constant-time boundary and
  direction checks.
- Therefore, total time complexity is O(M * N).

Space Complexity : O(1) Auxiliary Space
- Only a constant number of variables are used for
  tracking position and direction.
- The result vector requires O(M * N) space.
- The input matrix is modified in-place to mark visited
  positions.

Idea:
1. Initialize the matrix dimensions:
   - rows = Number of rows.
   - cols = Number of columns.

2. Start traversal from the top-left corner:
   - x = 0, y = 0.
   - dx = 1, dy = 0.
   - Initially, movement is towards the right.

3. Traverse exactly rows * cols elements:
   - Add the current matrix element to the result.
   - Mark the current position as visited by replacing
     its value with -101.

4. Before moving to the next position:
   - Check whether the next position is inside the matrix.
   - Check whether the next position has already been visited.

5. If the next position is invalid or already visited:
   - Change the traversal direction using:

       temp = dx;
       dx = -dy;
       dy = temp;

   - This rotates the movement direction clockwise.

6. Update the current position:
   - x += dx
   - y += dy

7. Continue until every matrix element has been visited.
8. Return the result vector containing elements in
   clockwise spiral order.

Key Insight:
Instead of maintaining four separate boundaries
(top, bottom, left, right), this approach uses direction
vectors and marks visited cells.

Whenever the next position is outside the matrix or
already visited, the direction changes clockwise.

Direction transitions:

- Right -> Down
- Down  -> Left
- Left  -> Up
- Up    -> Right

Important Concepts:
- Simulation: Directly simulates movement through the matrix.
- Direction Vectors: dx and dy represent horizontal and
  vertical movement.
- Clockwise Rotation: Changes direction using
  (dx, dy) -> (-dy, dx).
- Visited Marking: Uses -101 to identify processed cells.
- Boundary Checking: Prevents movement outside the matrix.
- Single Traversal: Every element is processed exactly once.

Complexity Variables:
- M = Number of rows in the matrix.
- N = Number of columns in the matrix.

Implementation Note:
This implementation assumes:
1. The matrix is non-empty.
2. All original matrix values are within [-100, 100],
   ensuring -101 is a safe visited marker.

The input matrix is modified during traversal. If preserving
the original matrix is required, use a separate visited
matrix or the four-boundary approach.

------------------------------------------------------------
*/

class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        int x = 0;
        int y = 0;
        int dx = 1;
        int dy = 0;
        vector<int> res;

        for (int i = 0; i < rows * cols; i++) {
            res.push_back(matrix[y][x]);
            matrix[y][x] = -101;

            if (!(0 <= x + dx && x + dx < cols && 0 <= y + dy && y + dy < rows) || matrix[y+dy][x+dx] == -101) {
                int temp = dx;
                dx = -dy;
                dy = temp;
            }

            x += dx;
            y += dy;
        }

        return res;
    }        
};