/*
------------------------------------------------------------
Problem : Pacific Atlantic Water Flow (LeetCode 417)
Pattern : Graph + Reverse DFS (Flood Fill)

Time Complexity : O(R × C)
Space Complexity : O(R × C)

Idea:
- Start DFS from all Pacific border cells.
- Start DFS from all Atlantic border cells.
- Traverse only to neighboring cells with height greater
  than or equal to the current cell.
- Cells reachable from both oceans form the answer.

Key Insight:
Instead of checking whether every cell can reach an ocean,
reverse the process and let each ocean expand inward.
The intersection of the two reachable sets is the result.
------------------------------------------------------------
*/

class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        if (heights.empty() || heights[0].empty()) {
            return {};
        }
        int r = heights.size();
        int c = heights[0].size();

        vector<vector<bool>>pacific(r, vector<bool>(c, false));
        vector<vector<bool>>atlantic(r, vector<bool>(c, false));

        for(int i = 0; i < r; i++) {
            DFSHelper(i, 0, heights[i][0], heights, pacific);
            DFSHelper(i, c - 1, heights[i][c - 1], heights, atlantic);
        }

        for(int j = 0; j < c; j++) {
            DFSHelper(0, j, heights[0][j], heights, pacific);
            DFSHelper(r - 1, j, heights[r - 1][j], heights, atlantic);
        }

        vector<vector<int>> results;
        for(int i = 0; i < r; i++) {
            for(int j = 0; j < c; j++) {
                if(pacific[i][j] && atlantic[i][j]){
                    results.push_back({i, j});
                }
            }
        }
        return results;
        
    }
    void DFSHelper(int row, int column, int previousHeight, vector<vector<int>>& heights, vector<vector<bool>>& visited) {
        int r = heights.size();
        int c = heights[0].size();

        // Base Cases
        if(row < 0 || row >= r || column < 0 || column >= c) {
            return;
        }
        if(heights[row][column] < previousHeight) {
            return;
        }
        if(visited[row][column]) {
            return;
        }
        visited[row][column] = true;

        DFSHelper(row + 1, column, heights[row][column], heights, visited);
        DFSHelper(row - 1, column, heights[row][column], heights, visited);
        DFSHelper(row, column + 1, heights[row][column], heights, visited);
        DFSHelper(row, column - 1, heights[row][column], heights, visited);
    }
};
