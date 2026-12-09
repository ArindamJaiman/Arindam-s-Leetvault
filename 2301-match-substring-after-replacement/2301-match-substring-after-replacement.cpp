
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        const int A = 128;
        int n = s.size(), m = sub.size();
        int W = (m + 63) / 64;

        bool can[A][A] = {};

        for (auto& p : mappings)
            can[(unsigned char)p[0]][(unsigned char)p[1]] = true;

        vector<vector<unsigned long long>> mask(A, vector<unsigned long long>(W, 0));

        for (int j = 0; j < m; j++) {
            int x = (unsigned char)sub[j];
            int w = j / 64;
            unsigned long long bit = 1ULL << (j % 64);

            mask[x][w] |= bit;

            for (int c = 0; c < A; c++)
                if (can[x][c])
                    mask[c][w] |= bit;
        }

        vector<unsigned long long> dp(W, 0);

        for (unsigned char c : s) {
            unsigned long long carry = 1;

            for (int w = 0; w < W; w++) {
                unsigned long long next = dp[w] >> 63;
                dp[w] = ((dp[w] << 1) | carry) & mask[c][w];
                carry = next;
            }

            if ((dp[(m - 1) / 64] >> ((m - 1) % 64)) & 1ULL)
                return true;
        }

        return false;
    }
};
