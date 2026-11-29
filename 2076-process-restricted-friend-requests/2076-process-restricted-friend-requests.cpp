class Solution {
public:
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> ans;

        for (auto& req : requests) {
            int u = req[0];
            int v = req[1];

            int pu = find(u);
            int pv = find(v);

            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;

            for (auto& r : restrictions) {
                int x = find(r[0]);
                int y = find(r[1]);

                if ((pu == x && pv == y) ||
                    (pu == y && pv == x)) {
                    valid = false;
                    break;
                }
            }

            ans.push_back(valid);

            if (valid) {
                parent[pu] = pv;
            }
        }

        return ans;
    }
};
