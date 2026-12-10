class Solution {
private:
    int drow[4] = {-1, 0, 1, 0};
    int dcol[4] = {0, 1, 0, -1};
    void dfs(int i, int j, int m, int n, int color, vector<vector<bool>>& vis, vector<vector<int>>& grid) {
        vis[i][j] = true;

        for (int k = 0; k < 4; k++) {
            int r = i + drow[k];
            int c = j + dcol[k];

            if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == grid[i][j] && !vis[r][c]) {
                dfs(r, c, m, n, color, vis, grid);
            }
        }
        grid[i][j] = color;
    }
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int m = image.size(), n = image[0].size();
        vector<vector<bool>> vis(m, vector<bool> (n, false));

        vector<vector<int>> newGrid = image;

        dfs(sr, sc, m, n, color,  vis, newGrid);

        return newGrid;
    }
};