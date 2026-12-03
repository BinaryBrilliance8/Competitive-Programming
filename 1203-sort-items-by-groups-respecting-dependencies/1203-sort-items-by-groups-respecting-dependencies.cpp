class Solution {
    vector<int> topoSort(const vector<vector<int>>& adj, vector<int>& indegree) {
        int n = adj.size();
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indegree[i] == 0) q.push(i);
        }

        vector<int> order;
        order.reserve(n);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        return (int)order.size() == n ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Give each ungrouped item its own unique group ID
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemIndegree(n, 0), groupIndegree(m, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;

                if (group[prev] != group[curr]) {
                    groupGraph[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemGraph, itemIndegree);
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        // Group sorted items while preserving intra-group topological order
        vector<vector<int>> orderedGroups(m);
        for (int item : itemOrder) {
            orderedGroups[group[item]].push_back(item);
        }

        // Concatenate groups in inter-group topological order
        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : orderedGroups[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};