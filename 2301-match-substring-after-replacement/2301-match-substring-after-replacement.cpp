class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {false};
        for (const auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }

        int n = s.size();
        int k = sub.size();

        for (int i = 0; i <= n - k; ++i) {
            bool match = true;
            for (int j = 0; j < k; ++j) {
                if (s[i + j] != sub[j] && !canReplace[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }

        return false;
    }
};