class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> ans;
        vector<int> current;
        backtrack(candidates, target, 0, current, ans);
        return ans;
    }

private:
    void backtrack(const vector<int>& candidates, int remaining, int start, vector<int>& current, vector<vector<int>>& ans) {
        if (remaining == 0) {
            ans.push_back(current);
            return;
        }
        for (int i = start; i < static_cast<int>(candidates.size()); ++i) {
            if (candidates[i] > remaining) {
                break;
            }
            current.push_back(candidates[i]);
            backtrack(candidates, remaining - candidates[i], i, current, ans);
            current.pop_back();
        }
    }
};
