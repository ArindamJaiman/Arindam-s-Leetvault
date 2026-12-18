class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        using ll = long long;

        struct Line {
            ll m, b;

            ll eval(ll x) const {
                return m * x + b;
            }
        };

        ll total = accumulate(cost.begin(), cost.end(), 0LL);
        ll s = 0, c = 0, dp = 0;

        vector<Line> hull;
        hull.reserve(nums.size() + 1);
        hull.push_back({0, k * total});

        int head = 0;

        for (int i = 0; i < nums.size(); ++i) {
            s += nums[i];
            c += cost[i];

            while (head + 1 < hull.size() &&
                   hull[head + 1].eval(s) <= hull[head].eval(s))
                ++head;

            dp = s * c + hull[head].eval(s);

            Line cur = {-c, dp + k * (total - c)};

            while (hull.size() > head + 1) {
                const auto& a = hull[hull.size() - 2];
                const auto& b = hull.back();

                if ((b.b - a.b) * (b.m - cur.m) >=
                    (cur.b - b.b) * (a.m - b.m))
                    hull.pop_back();
                else
                    break;
            }

            hull.push_back(cur);
        }

        return dp;
    }
};