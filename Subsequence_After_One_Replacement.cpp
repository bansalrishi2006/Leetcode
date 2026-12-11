class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        if (n > m) {
            return false;
        }

        vector<int> prefix(n + 1, m);
        prefix[0] = -1;
        for (int i = 0; i < n; ++i) {
            int prev = prefix[i];
            if (prev == m) {
                prefix[i + 1] = m;
                continue;
            }
            int pos = prev + 1;
            while (pos < m && t[pos] != s[i]) {
                ++pos;
            }
            prefix[i + 1] = pos;
        }

        if (prefix[n] < m) {
            return true;
        }

        vector<int> suffix(n + 1, -1);
        suffix[n] = m;
        for (int i = n - 1; i >= 0; --i) {
            int next_bound = suffix[i + 1];
            if (next_bound == -1) {
                suffix[i] = -1;
                continue;
            }
            int pos = next_bound - 1;
            while (pos >= 0 && t[pos] != s[i]) {
                --pos;
            }
            suffix[i] = pos;
        }

        for (int i = 0; i < n; ++i) {
            int left = prefix[i];
            int right = suffix[i + 1];
            if (left != m && right != -1 && right - left >= 2) {
                return true;
            }
        }

        return false;
    }
};
