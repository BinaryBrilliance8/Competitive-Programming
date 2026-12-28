class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // 1. Mark ranges illuminated by existing bulbs
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left]++;
                diff[right + 1]--;
            }
        }

        // 2. Sweep left-to-right and greedily cover dark spots
        int active = 0;
        int coveredUntil = -1;
        int addedBulbs = 0;

        for (int i = 0; i < n; ++i) {
            active += diff[i];
            if (active == 0 && i > coveredUntil) {
                addedBulbs++;
                coveredUntil = i + 2; // Place bulb at i + 1, covering [i, i + 2]
            }
        }

        return addedBulbs;
    }
};