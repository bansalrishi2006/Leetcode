class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canMap[128][128] = {false};
        for (int i = 0; i < 128; ++i) {
            canMap[i][i] = true;
        }
        for (const auto& m : mappings) {
            canMap[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = s.size();
        int m = sub.size();
        if (m > n) {
            return false;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char oldChar = static_cast<unsigned char>(sub[j]);
                unsigned char targetChar = static_cast<unsigned char>(s[i + j]);
                if (!canMap[oldChar][targetChar]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};
