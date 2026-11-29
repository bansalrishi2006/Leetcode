class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) {
            return {};
        }

        vector<string> mapping = {
            "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
        };
        vector<string> result;
        string current;

        auto backtrack = [&](auto& self, int index) -> void {
            if (index == static_cast<int>(digits.size())) {
                result.push_back(current);
                return;
            }

            const string& letters = mapping[digits[index] - '0'];
            for (char ch : letters) {
                current.push_back(ch);
                self(self, index + 1);
                current.pop_back();
            }
        };

        backtrack(backtrack, 0);
        return result;
    }
};
