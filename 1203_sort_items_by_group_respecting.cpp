
class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree,
                         vector<int> nodes) {

        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (ans.size() != nodes.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build graphs
        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {

                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;

                } else {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;

                }
            }
        }

        // All group nodes
        vector<int> groups(m);

        for (int i = 0; i < m; i++) {
            groups[i] = i;
        }

        // Topological sort groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, groups);

        if (groupOrder.empty()) {
            return {};
        }

        // Topological sort items
        vector<vector<int>> itemsInGroup(m);

        for (int i = 0; i < n; i++) {
            itemsInGroup[group[i]].push_back(i);
        }

        vector<int> result;

        for (int g : groupOrder) {

            vector<int> order =
                topoSort(itemGraph, itemIndegree,
                         itemsInGroup[g]);

            if (order.empty() && !itemsInGroup[g].empty()) {
                return {};
            }

            for (int x : order) {
                result.push_back(x);
            }
        }

        return result;
    }
};
