class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size(), top = 0, first = 0;

        while (first < n && !lights[first]) ++first;
        if (first == n) return (n + 2) / 3;

        int gap = first - lights[first];

        for (int j = 0; j < gap; j += 3)
            lights[top++] = j;

        int reach = first + lights[first];

        for (int i = first + 1; i < n; ++i) {
            int v = lights[i];

            if (v) {
                int left = i - v;

                while (top && lights[top - 1] >= left)
                    --top;

                reach = max(reach, i + v);
            } else if (i > reach) {
                lights[top++] = i;
                reach = i + 2;
            }
        }

        return top;
    }
};