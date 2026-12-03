class Solution {
public:
    vector<int> topoSort(
        vector<vector<int>>& graph,
        vector<int>& indegree,
        vector<int>& nodes
    ) {
        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> order;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (order.size() != nodes.size()) {
            return {};
        }

        return order;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        int totalGroups = m;

        vector<vector<int>> groupItems(n + m);

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }

            groupItems[group[i]].push_back(i);
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                if (group[i] == group[j]) {
                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;
                } else {
                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> groups;

        for (int i = 0; i < totalGroups; i++) {
            groups.push_back(i);
        }

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, groups);

        if (groupOrder.empty() && totalGroups > 0) {
            return {};
        }

        vector<int> ans;

        for (int g : groupOrder) {
            vector<int> items =
                topoSort(itemGraph, itemIndegree, groupItems[g]);

            if (items.size() != groupItems[g].size()) {
                return {};
            }

            for (int x : items) {
                ans.push_back(x);
            }
        }

        return ans;
    }
};
