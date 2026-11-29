class Solution {
private:
    vector<int> parent;
    vector<int> rank;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) {
            return;
        }
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        rank.assign(n, 0);

        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = find(req[0]);
            int rootV = find(req[1]);

            if (rootU == rootV) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]);
                int rootY = find(res[1]);

                if ((rootU == rootX && rootV == rootY) || (rootU == rootY && rootV == rootX)) {
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                unite(rootU, rootV);
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
