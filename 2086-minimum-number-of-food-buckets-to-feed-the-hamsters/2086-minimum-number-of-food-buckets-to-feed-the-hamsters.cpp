class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // 1. Greedily place a bucket to the right if possible
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    buckets++;
                    i += 2; // Skip i+1 (bucket) and i+2 (already fed if 'H')
                }
                // 2. Otherwise, place a bucket to the left if possible
                else if (i > 0 && hamsters[i - 1] == '.') {
                    buckets++;
                }
                // 3. No adjacent empty spot available
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};