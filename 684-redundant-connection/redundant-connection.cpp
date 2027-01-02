
class disjoint {
    vector<int> rank, parent;

public:
    disjoint(int n) {
        rank.assign(n + 1, 1);
        parent.assign(n + 1, 0);

        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int findUlti(int node) {
        if (node == parent[node]) {
            return node;
        }

        return parent[node] = findUlti(parent[node]);
    }

    void unionbyrank(int u, int v) {
        int ult_u = findUlti(u);
        int ult_v = findUlti(v);

        if (ult_u == ult_v) return;

        if (rank[ult_u] > rank[ult_v]) {
            parent[ult_v] = ult_u;
        }
        else if (rank[ult_u] < rank[ult_v]) {
            parent[ult_u] = ult_v;
        }
        else {
            parent[ult_v] = ult_u;
            rank[ult_u]++;
        }
    }
};

class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();

        disjoint ds(n);

        vector<int> ans;

        for (int i = 0; i < n; i++) {
            int u = edges[i][0];
            int v = edges[i][1];

            int ultx = ds.findUlti(u);
            int ulty = ds.findUlti(v);

            if (ultx == ulty) {
                ans = {u, v};
            }
            else {
                ds.unionbyrank(u, v);
            }
        }

        return ans;
    }
};
