class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i]) {
                diff[max(0, i - lights[i])]++;
                diff[min(n, i + lights[i] + 1)]--;
            }
        }

        int active = 0, ans = 0, covered = -1;

        for (int i = 0; i < n; i++) {
            active += diff[i];

            if (active == 0 && i > covered) {
                ans++;
                covered = i + 2;
            }
        }

        return ans;
    }
};