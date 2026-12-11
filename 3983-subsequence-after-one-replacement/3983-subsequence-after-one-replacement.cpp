class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        vector<int> L(n, m);
        int j = 0;

        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }

            if (j < m) {
                L[i] = j;
                ++j;
            } else {
                break;
            }
        }

        int r = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; --i) {
            int prevL = (i > 0) ? L[i - 1] : -1;

            if (r - prevL >= 2) {
                return true;
            }

            while (j >= 0 && t[j] != s[i]) {
                --j;
            }

            if (j >= 0) {
                r = j;
                --j;
            } else {
                r = -1;
            }
        }

        return false;
    }
};