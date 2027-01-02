class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<vector<pair<int, int>>> adj(n);
#define pp pair<int, int>

priority_queue<pp, vector<pp>, greater<pp>> pq;
        vector<int> vis(n, 0);

        pq.push({0, 0});
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) {
                    continue;
                }
                int dis = abs(points[i][0] - points[j][0]) +
                          abs(points[i][1] - points[j][1]);
                adj[i].push_back({j, dis});
            }
        }

        int sum = 0;
        while (!(pq.empty())) {
            auto [wt, node] = pq.top();
            pq.pop();
            if (vis[node] == 1) {
                continue;
            }
            sum+=wt;
            vis[node] = 1;

            for (auto it : adj[node]) {
                pq.push({it.second, it.first});
            }
        }
        return sum;
    }
};