class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = static_cast<int>(profits.size());
        vector<pair<int, int>> projects;
        projects.reserve(n);

        for (int i = 0; i < n; ++i) {
            projects.emplace_back(capital[i], profits[i]);
        }

        sort(projects.begin(), projects.end());

        priority_queue<int> maxProfitHeap;
        long long currentCapital = w;
        int idx = 0;

        for (int step = 0; step < k; ++step) {
            while (idx < n && projects[idx].first <= currentCapital) {
                maxProfitHeap.push(projects[idx].second);
                ++idx;
            }

            if (maxProfitHeap.empty()) {
                break;
            }

            currentCapital += maxProfitHeap.top();
            maxProfitHeap.pop();
        }

        return static_cast<int>(currentCapital);
    }
};
