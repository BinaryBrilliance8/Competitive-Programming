#include <algorithm>
#include <string>
#include <vector>

class Solution {
public:
    int minDeletion(std::string s, int k) {
        int freq[26] = {0};
        for (char c : s) {
            freq[c - 'a']++;
        }

        std::vector<int> counts;
        for (int f : freq) {
            if (f > 0) {
                counts.push_back(f);
            }
        }

        if (counts.size() <= k) {
            return 0;
        }

        std::sort(counts.begin(), counts.end());

        int deletions = 0;
        int toRemove = counts.size() - k;
        for (int i = 0; i < toRemove; i++) {
            deletions += counts[i];
        }

        return deletions;
    }
};