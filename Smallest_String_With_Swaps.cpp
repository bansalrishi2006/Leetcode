class Solution {
    struct DSU {
        vector<int> parent, rank;

        DSU(int n) : parent(n), rank(n, 0) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        void unite(int a, int b) {
            int ra = find(a);
            int rb = find(b);
            if (ra == rb) return;
            if (rank[ra] < rank[rb]) swap(ra, rb);
            parent[rb] = ra;
            if (rank[ra] == rank[rb]) rank[ra]++;
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            groups[dsu.find(i)].push_back(i);
        }

        for (auto& [root, indices] : groups) {
            string chars;
            chars.reserve(indices.size());
            for (int idx : indices) {
                chars.push_back(s[idx]);
            }
            sort(chars.begin(), chars.end());
            sort(indices.begin(), indices.end());
            for (size_t k = 0; k < indices.size(); k++) {
                s[indices[k]] = chars[k];
            }
        }

        return s;
    }
};
