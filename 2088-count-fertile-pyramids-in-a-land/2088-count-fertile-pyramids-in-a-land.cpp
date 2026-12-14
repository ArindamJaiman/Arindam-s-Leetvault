class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        if (m < 2 || n < 3) return 0;

        int ans = 0;

        for (int i = m - 2; i >= 0; --i) {
            for (int j = 1; j < n - 1; ++j) {
                if (grid[i][j]) {
                    int h = min({
                        grid[i + 1][j - 1],
                        grid[i + 1][j],
                        grid[i + 1][j + 1]
                    });
                    grid[i][j] += h;
                    ans += h;
                }
            }
        }

        for (auto& row : grid)
            for (int& x : row)
                x = (x != 0);

        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n - 1; ++j) {
                if (grid[i][j]) {
                    int h = min({
                        grid[i - 1][j - 1],
                        grid[i - 1][j],
                        grid[i - 1][j + 1]
                    });
                    grid[i][j] += h;
                    ans += h;
                }
            }
        }

        return ans;
    }
};