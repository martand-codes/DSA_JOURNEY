/*
------------------------------------------------------------
Problem : 867. Transpose Matrix
Pattern : Matrix / 2D Array Manipulation

Time Complexity : O(M * N)
- Initialize the result matrix with N rows and M columns.
- Traverse every element of the original matrix exactly once.
- Each element is copied to its transposed position in O(1).

Space Complexity : O(M * N)
- The result matrix contains N * M elements.
- No additional auxiliary data structures are used.

Idea:
1. Let M represent the number of rows and N represent
   the number of columns in the original matrix.

2. Create a result matrix with:
   - N rows.
   - M columns.

3. Traverse the original matrix using two nested loops:
   - Outer loop iterates through rows.
   - Inner loop iterates through columns.

4. For every element at position (r, c):
   - Place it at position (c, r) in the result matrix.

       res[c][r] = matrix[r][c];

5. Return the result matrix.

Key Insight:
Transposing a matrix means converting its rows into columns
and its columns into rows.

Every element at position (r, c) moves to position (c, r).

The dimensions of the matrix are therefore reversed:
M x N becomes N x M.

Important Concepts:
- Matrix Transposition: Swaps row and column indices.
- 2D Vector: Stores the resulting matrix dynamically.
- Nested Loops: Traverse every matrix element.
- Index Mapping: Original (r, c) becomes (c, r).
- Rectangular Matrices: Works for both square and
  non-square matrices.

Complexity Variables:
- M = Number of rows in the original matrix.
- N = Number of columns in the original matrix.

Implementation Note:
The solution assumes the input matrix is non-empty because
it accesses matrix[0].size() during initialization.

------------------------------------------------------------
*/

class Solution {
public:
    vector<vector<int>> transpose(vector<vector<int>>& matrix) {
        vector<vector<int>> res(matrix[0].size(), vector<int>(matrix.size(), 0));

        for (size_t r = 0; r < matrix.size(); r++) {
            for (size_t c = 0; c < matrix[0].size(); c++) {
                res[c][r] = matrix[r][c];
            }
        }

        return res;        
    }
};