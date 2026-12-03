class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }

        int totalGroups = nextGroupId;

        vector<vector<int>> itemGraph(n);
        vector<int> itemInDegree(n, 0);

        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupInDegree(totalGroups, 0);

        for (int i = 0; i < n; ++i) {
            int currGroup = group[i];
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemInDegree[i]++;

                int prevGroup = group[prev];
                if (prevGroup != currGroup) {
                    groupGraph[prevGroup].push_back(currGroup);
                    groupInDegree[currGroup]++;
                }
            }
        }

        auto topoSort = [](int numNodes, const vector<vector<int>>& adj, vector<int> inDegree) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < numNodes; ++i) {
                if (inDegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(numNodes);

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : adj[u]) {
                    if (--inDegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            if (static_cast<int>(order.size()) != numNodes) {
                return {};
            }
            return order;
        };

        vector<int> groupOrder = topoSort(totalGroups, groupGraph, groupInDegree);
        if (groupOrder.empty()) {
            return {};
        }

        vector<int> itemOrder = topoSort(n, itemGraph, itemInDegree);
        if (itemOrder.empty()) {
            return {};
        }

        unordered_map<int, vector<int>> groupedItems;
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder) {
            auto it = groupedItems.find(g);
            if (it != groupedItems.end()) {
                result.insert(result.end(), it->second.begin(), it->second.end());
            }
        }

        return result;
    }
};
