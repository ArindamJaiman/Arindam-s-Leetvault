class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int len = 1, prev = 0, best = 1, ans = 1;

        for (int i = 1; i < n; ++i) {
            int old = len;

            if (nums[i] >= nums[i - 1]) {
                ++len;
                ++best;
            } else {
                len = 1;
                best = 2;
            }

            if (i >= 2 && nums[i] >= nums[i - 2])
                best = max(best, prev + 2);

            ans = max(ans, max(best, old + 1));
            prev = old;
        }

        return ans;
    }
};