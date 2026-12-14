class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int ans = 0;

        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (r == m - 1 || c == 0 || c == n - 1) {
                        dp[r][c] = 1;
                    } else {
                        dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    }
                    if (dp[r][c] > 1) {
                        ans += dp[r][c] - 1;
                    }
                }
            }
        }

        vector<vector<int>> invDp(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (r == 0 || c == 0 || c == n - 1) {
                        invDp[r][c] = 1;
                    } else {
                        invDp[r][c] = 1 + min({invDp[r - 1][c - 1], invDp[r - 1][c], invDp[r - 1][c + 1]});
                    }
                    if (invDp[r][c] > 1) {
                        ans += invDp[r][c] - 1;
                    }
                }
            }
        }

        return ans;
    }
};
