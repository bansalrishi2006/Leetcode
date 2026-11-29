class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> ans;
        vector<int> current;
        backtrack(1, n, k, current, ans);
        return ans;
    }

private:
    void backtrack(int start, int n, int k, vector<int>& current, vector<vector<int>>& ans) {
        if (current.size() == static_cast<size_t>(k)) {
            ans.push_back(current);
            return;
        }
        int needed = k - static_cast<int>(current.size());
        int limit = n - needed + 1;
        for (int i = start; i <= limit; ++i) {
            current.push_back(i);
            backtrack(i + 1, n, k, current, ans);
            current.pop_back();
        }
    }
};
