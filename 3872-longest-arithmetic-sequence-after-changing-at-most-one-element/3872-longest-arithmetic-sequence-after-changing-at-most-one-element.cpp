class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        int ans = 3, left = 0, r = 0;

        for (int i = 0; i < n; ++i) {
            if (i + 1 < n && r <= i + 1) {
                r = i + 1;

                if (r + 1 < n) {
                    int d = nums[r + 1] - nums[r];
                    ++r;

                    while (r + 1 < n &&
                           nums[r + 1] - nums[r] == d)
                        ++r;
                }
            }

            int right = r - i;

            ans = max(ans, 1 + max(left, right));

            if (i > 0 && i + 1 < n) {
                int gap = nums[i + 1] - nums[i - 1];

                if (gap % 2 == 0) {
                    int d = gap / 2;

                    int L = (left >= 2 &&
                             nums[i - 1] - nums[i - 2] == d)
                            ? left : 1;

                    int R = (right >= 2 &&
                             nums[i + 2] - nums[i + 1] == d)
                            ? right : 1;

                    ans = max(ans, L + R + 1);
                }
            }

            if (i < 2 || nums[i] - nums[i - 1] ==
                         nums[i - 1] - nums[i - 2])
                ++left;
            else
                left = 2;
        }

        return ans;
    }
};