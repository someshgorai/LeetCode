class Solution {
private:
    pair<int, int> getBottomRight(vector<vector<int>>& land, int i, int j, int m, int n) {
        while (i < m && land[i][j] == 1) i++;

        i--;
        while (j < n && land[i][j] == 1) j++;

        j--;

        return {i, j};
    }
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land[0].size();
        int m = land.size();

        vector<vector<int>> groups;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 1) {
                    if ((i == 0 || land[i - 1][j] == 0) && (j == 0 || land[i][j - 1] == 0)) {
                        auto [r2, c2] = getBottomRight(land, i, j, m, n);
                        groups.push_back({i, j, r2, c2});
                    }
                } 
            }
        }

        return groups;
    }
};