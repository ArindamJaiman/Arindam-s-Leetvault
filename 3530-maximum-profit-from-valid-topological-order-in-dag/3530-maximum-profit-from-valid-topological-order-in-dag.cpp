class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int pre[22] = {};
        for (const auto& e : edges)
            pre[e[1]] |= 1 << e[0];

        const int full = (1 << n) - 1;
        vector<int> dp(1 << n, -1);
        dp[0] = 0;

        auto dfs = [&](auto&& self, int mask) -> int {
            int& res = dp[mask];
            if (res != -1) return res;

            int pos = n - __builtin_popcount(mask) + 1;
            int available = 0, mn = INT_MAX, best = -1;

            for (int m = mask; m; m &= m - 1) {
                int i = __builtin_ctz(m);
                mn = min(mn, score[i]);

                if (!(pre[i] & mask)) {
                    available |= 1 << i;
                    if (best == -1 || score[i] < score[best])
                        best = i;
                }
            }

            if (score[best] == mn)
                return res = pos * mn + self(self, mask ^ (1 << best));

            res = 0;
            while (available) {
                int i = __builtin_ctz(available);
                available &= available - 1;

                res = max(res, pos * score[i] +
                          self(self, mask ^ (1 << i)));
            }

            return res;
        };

        return dfs(dfs, full);
    }
};