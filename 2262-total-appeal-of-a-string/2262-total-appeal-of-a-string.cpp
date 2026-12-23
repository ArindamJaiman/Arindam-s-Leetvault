class Solution {
public:
    long long appealSum(string s) {
        int last[26] = {};
        long long ans = 0, curr = 0;

        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - 'a';
            curr += i + 1 - last[c];
            last[c] = i + 1;
            ans += curr;
        }

        return ans;
    }
};