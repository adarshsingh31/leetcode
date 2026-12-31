class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;

        vector<vector<pair<int, int>>> adj(n + 1);

        for (int i = 0; i < times.size(); i++) {
            adj[times[i][0]].push_back({times[i][1], times[i][2]});
        }

        queue<pair<int, int>> qu;
        qu.push({k, 0});

        while (!qu.empty()) {
            auto [node, val] = qu.front();
            qu.pop();

            for (auto [nxt, add] : adj[node]) {
                int hu = val + add;

                if (dist[nxt] > hu) {
                    dist[nxt] = hu;
                    qu.push({nxt, hu});
                }
            }
        }

        int ans = 0;

        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) return -1;
            ans = max(ans, dist[i]);
        }

        return ans;
    }
};