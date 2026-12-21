class Solution {
    bool visited[41][41][2000] = {};
    int n1, n2;

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        if (i == n1 && j == n2) return diff == 0;
        if (visited[i][j][diff + 1000]) return false;
        visited[i][j][diff + 1000] = true;

        // Literal match when both prefixes are aligned
        if (diff == 0 && i < n1 && j < n2 && !isdigit(s1[i]) && !isdigit(s2[j])) {
            return s1[i] == s2[j] && dfs(s1, s2, i + 1, j + 1, 0);
        }

        // Advance s1 if it is behind or aligned
        if (diff <= 0 && i < n1) {
            if (isdigit(s1[i])) {
                int val = 0;
                for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (dfs(s1, s2, k + 1, j, diff + val)) return true;
                }
                return false; // Must consume the digit sequence in s1
            } else if (diff < 0) {
                return dfs(s1, s2, i + 1, j, diff + 1);
            }
        }

        // Advance s2 if it is behind or aligned
        if (diff >= 0 && j < n2) {
            if (isdigit(s2[j])) {
                int val = 0;
                for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (dfs(s1, s2, i, k + 1, diff - val)) return true;
                }
                return false; // Must consume the digit sequence in s2
            } else if (diff > 0) {
                return dfs(s1, s2, i, j + 1, diff - 1);
            }
        }

        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        n1 = s1.size();
        n2 = s2.size();
        return dfs(s1, s2, 0, 0, 0);
    }
};