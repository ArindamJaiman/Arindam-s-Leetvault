class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();

        bitset<1999> seen[41][41];

        auto dfs = [&](auto&& self, int i, int j, int d) -> bool {
            if (i == n && j == m)
                return d == 0;

            if (seen[i][j][d + 999])
                return false;

            seen[i][j][d + 999] = 1;

            if (d <= 0 && i < n && s1[i] <= '9') {
                int x = 0;

                for (int k = i; k < n && s1[k] <= '9'; ++k) {
                    x = x * 10 + s1[k] - '0';

                    if (self(self, k + 1, j, d + x))
                        return true;
                }

                return false;
            }

            if (d >= 0 && j < m && s2[j] <= '9') {
                int x = 0;

                for (int k = j; k < m && s2[k] <= '9'; ++k) {
                    x = x * 10 + s2[k] - '0';

                    if (self(self, i, k + 1, d - x))
                        return true;
                }

                return false;
            }

            if (d > 0)
                return j < m && self(self, i, j + 1, d - 1);

            if (d < 0)
                return i < n && self(self, i + 1, j, d + 1);

            return i < n && j < m && s1[i] == s2[j]
                && self(self, i + 1, j + 1, 0);
        };

        return dfs(dfs, 0, 0, 0);
    }
};