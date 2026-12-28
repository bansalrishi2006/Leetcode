class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        int added = 0;
        int cur = 0;

        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            if (cur == 0) {
                added++;
                if (i + 1 < n) cur += diff[i + 1];
                if (i + 2 < n) cur += diff[i + 2];
                i += 2;
            }
        }

        return added;
    }
};
