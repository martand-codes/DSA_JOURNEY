/*
------------------------------------------------------------
Problem : 48. Rotate Image
Pattern : Matrix / In-Place Manipulation / Layer-by-Layer Rotation

Time Complexity : O(N²)
- The algorithm processes the matrix layer by layer.
- Every element participates in at most one four-way rotation.
- Approximately N² / 4 groups of four elements are processed.
- Therefore, total time complexity is O(N²).

Space Complexity : O(1)
- The matrix is modified in-place.
- Only one temporary variable is used for swapping elements.

Idea:
1. Let N represent the number of rows and columns.
   - The input matrix is an N x N square matrix.
   - Initialize k = N - 1 as the last valid index.

2. Traverse the matrix layer by layer:
   - The outer loop processes only the first half of the rows.
   - The inner loop processes elements along the current
     layer, excluding already processed positions.

3. For every position (i, j), perform a four-way rotation
   of the corresponding elements:

   - Top:    mat[i][j]
   - Left:   mat[k-j][i]
   - Bottom: mat[k-i][k-j]
   - Right:  mat[j][k-i]

4. Store the top element in a temporary variable.

5. Move the elements clockwise:
   - Left element moves to Top.
   - Bottom element moves to Left.
   - Right element moves to Bottom.
   - Original Top element moves to Right.

6. Repeat for every position in the current layer.

7. Return nothing because the original matrix is modified
   directly.

Key Insight:
A 90-degree clockwise rotation can be performed by
rotating four corresponding elements in each layer.

Instead of creating another matrix, the algorithm swaps
elements directly using their transformed indices.

The coordinate transformation for clockwise rotation is:

    (i, j) -> (j, N - 1 - i)

Important Concepts:
- In-Place Rotation: Modifies the original matrix without
  allocating another matrix.
- Layer-by-Layer Processing: Rotates the outer layer first,
  followed by inner layers.
- Four-Way Swapping: Moves four corresponding elements
  simultaneously using a temporary variable.
- Coordinate Transformation: Maps each element to its
  clockwise rotated position.
- Boundary Management: Avoids processing already rotated
  elements.
- Square Matrix: The approach assumes an N x N matrix.

Complexity Variables:
- N = Number of rows and columns in the square matrix.
- k = N - 1, representing the last valid matrix index.

------------------------------------------------------------
*/

class Solution {
public:
    void rotate(vector<vector<int>>& mat) {
        int n = mat.size(), k = n - 1;
        for (int i = 0; i < n >> 1; i++)
            for (int j = i; j < k - i; j++) {
                int t = mat[i][j];
                mat[i][j] = mat[k - j][i];
                mat[k - j][i] = mat[k - i][k - j];
                mat[k - i][k - j] = mat[j][k - i];
                mat[j][k - i] = t;
            }
    }
};