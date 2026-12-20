class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        int st[1000], top = -1;
        long long ans = 0;

        for (int i = 0; i <= n; ++i) {
            while (top >= 0 &&
                   (i == n || nums[st[top]] <= nums[i])) {
                int j = st[top--];
                int k = top >= 0 ? st[top] : -1;
                ans += 1LL * nums[j] * (j - k) * (i - j);
            }
            st[++top] = i;
        }

        top = -1;
        for (int i = 0; i <= n; ++i) {
            while (top >= 0 &&
                   (i == n || nums[st[top]] >= nums[i])) {
                int j = st[top--];
                int k = top >= 0 ? st[top] : -1;
                ans -= 1LL * nums[j] * (j - k) * (i - j);
            }
            st[++top] = i;
        }

        return ans;
    }
};