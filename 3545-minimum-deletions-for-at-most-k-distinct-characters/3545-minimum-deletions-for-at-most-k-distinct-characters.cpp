class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {}, distinct = 0, ans = 0;

        for (char c : s)
            if (++freq[c - 'a'] == 1)
                ++distinct;

        if (distinct <= k) return 0;

        sort(freq, freq + 26);

        for (int f : freq) {
            if (!f) continue;
            ans += f;
            if (--distinct == k) break;
        }

        return ans;
    }
};