/*
------------------------------------------------------------
Problem : 73. Set Matrix Zeroes
Pattern : Matrix / In-Place Manipulation / Marker Technique

Time Complexity : O(M * N)
- First traversal checks every matrix element and records
  zero markers in the first row and first column.
- Second traversal processes the matrix in reverse order.
- Both traversals take O(M * N) time.

Space Complexity : O(1)
- Uses the first row and first column as marker storage.
- Only one additional boolean variable is required.
- No extra matrix or auxiliary data structure is created.

Idea:
1. Initialize a boolean variable zeroinFirstCol to false.
   - It tracks whether the first column originally
     contained any zero.

2. First Traversal:
   - Iterate through every row.
   - Check whether the first column contains zero.
     If yes, set zeroinFirstCol to true.
   - Traverse the remaining columns starting from column 1.
   - If an element is zero:
     - Mark its corresponding row by setting matrix[row][0]
       to zero.
     - Mark its corresponding column by setting
       matrix[0][col] to zero.

3. Second Traversal:
   - Traverse the matrix in reverse order, starting from
     the bottom-right corner.
   - For each element excluding the first column:
     - If its row marker or column marker is zero,
       set the element to zero.
   - After processing the remaining columns of a row:
     - If zeroinFirstCol is true, set the first-column
       element of that row to zero.

4. The matrix is now updated according to the requirement.

Key Insight:
Instead of using an additional row-marker and column-marker
array, the first row and first column themselves are used
to store zero information.

The first column requires a separate boolean variable
because matrix[0][0] is shared by the first row and
first column.

Reverse traversal is important because it preserves the
original marker values in the first row and first column
until they have been used to update the remaining cells.

Important Concepts:
- In-Place Modification: Updates the original matrix.
- Marker Technique: Uses the first row and first column
  to record which rows and columns must become zero.
- First Column Tracking: Uses a separate boolean to
  distinguish the first column's original zero state.
- Reverse Traversal: Prevents marker values from being
  overwritten before they are used.
- Constant Auxiliary Space: Avoids additional arrays.

Complexity Variables:
- M = Number of rows in the matrix.
- N = Number of columns in the matrix.

------------------------------------------------------------
*/

class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        bool zeroinFirstCol = false;
        for (int row = 0; row < matrix.size(); row++) {
            if (matrix[row][0] == 0) zeroinFirstCol = true;
            for (int col = 1; col < matrix[0].size(); col++) {
                if (matrix[row][col] == 0) {
                    matrix[row][0] = 0;
                    matrix[0][col] = 0;
                }
            }
        }

        for (int row = matrix.size() - 1; row >= 0; row--) {
            for (int col = matrix[0].size() - 1; col >= 1; col--) {
                if (matrix[row][0] == 0 || matrix[0][col] == 0) {
                    matrix[row][col] = 0;
                }
            }
            if (zeroinFirstCol) {
                matrix[row][0] = 0;
            }
        }
    }
};