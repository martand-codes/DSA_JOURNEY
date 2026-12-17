/*
------------------------------------------------------------
Problem : 733. Flood Fill
Pattern : Graph Traversal - Depth First Search (DFS)
          + Matrix / Grid Traversal

Time Complexity :
O(N * M)

- In the worst case, every cell in the image belongs to
  the same connected component.
- Each cell is visited and recolored at most once.
- Each cell checks its 4 adjacent neighbors.

Space Complexity :
O(N * M)

- Recursive DFS can use O(N * M) stack space in the
  worst case when the entire image is connected.
- The input image is modified in-place, so no separate
  visited matrix is required.

Idea:
1. Store the dimensions of the image:
   - n = Number of rows.
   - m = Number of columns.

2. Store the original color of the starting pixel in
   matchingColor.

3. If the starting pixel already has the target color,
   return the image immediately.
   - This prevents unnecessary traversal and infinite
     recursion.

4. Recolor the starting pixel with the target color.

5. Start DFS from the starting pixel.

6. In DFS:
   - Explore all four directions using the rows[] and
     cols[] direction arrays.
   - Calculate the neighboring cell coordinates.
   - Check whether the neighboring cell is within bounds
     using isValid().
   - Check whether its color matches matchingColor.
   - If both conditions are satisfied:
       a. Recolor the neighboring cell.
       b. Recursively explore its neighbors.

7. Once DFS finishes, return the modified image.

Key Insight:
- Flood Fill is equivalent to finding the connected
  component of the starting pixel in a grid.
- Only horizontally and vertically adjacent pixels with
  the original starting color are considered connected.
- Recoloring a cell immediately acts as a visited marker.
- This eliminates the need for an additional visited
  matrix.

Important Concepts:
- Direction Arrays: Efficiently explore four neighbors.
- Boundary Checking: Prevents accessing invalid indices.
- In-place Modification: Recolored cells are not visited
  again because their color no longer matches the original.
- Early Return: Handles the case where original and target
  colors are identical.

Complexity Variables:
- N = Number of rows.
- M = Number of columns.
- Total cells = N * M.

------------------------------------------------------------
*/


class Solution {
public:
    int rows[4] = {-1, 1, 0, 0};
    int cols[4] = {0, 0, -1, 1};
    int n, m;
    bool isValid(int r, int c) { return (r >= 0 && r < n && c >= 0 && c < m); }
    void DFS(int r, int c, int& matchingColor, int& color,
             vector<vector<int>>& image) {
        for (int k = 0; k < 4; k++) {
            int newR = r + rows[k];
            int newC = c + cols[k];
            if (isValid(newR, newC) && (image[newR][newC] == matchingColor)) {
                image[newR][newC] = color;
                DFS(newR, newC, matchingColor, color, image);
            }
        }
    }
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc,
                                  int color) {
        if (image[sr][sc] == color)
            return image;
        int matchingColor = image[sr][sc];
        n = image.size();
        m = image[0].size();
        image[sr][sc] = color;
        DFS(sr, sc, matchingColor, color, image);
        return image;
    }
};