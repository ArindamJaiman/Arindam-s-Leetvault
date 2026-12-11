class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();

        if (m > n) return false;

        int i = 0, j = 0;

        for (char c : t) {
            if (s[j] == c)
                ++j;
            else if (i == j)
                ++j;

            if (s[i] == c)
                ++i;

            if (j == m)
                return true;
        }

        return false;
    }
};