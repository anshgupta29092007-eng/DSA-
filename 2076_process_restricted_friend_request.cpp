
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> ans;

        for (auto &req : requests) {
            int u = req[0];
            int v = req[1];

            int ru = find(u);
            int rv = find(v);

            // Already in the same group
            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;

            // Check every restriction
            for (auto &r : restrictions) {
                int x = find(r[0]);
                int y = find(r[1]);

                // Would merging ru and rv
                // violate this restriction?
                if ((x == ru && y == rv) ||
                    (x == rv && y == ru)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                unite(ru, rv);
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
