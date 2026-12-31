class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst,
                          int k) {
        using pp = pair<int, pair<int, int>>;
        priority_queue<pp, vector<pp>, greater<pp>> pq;

        vector<vector<pair<int, int>>> adj(n);

        for (auto &f : flights) {
            adj[f[0]].push_back({f[1], f[2]});
        }

        pq.push({0, {src, 0}});

        vector<vector<int>> dist(n, vector<int>(k + 2, INT_MAX));
        dist[src][0] = 0;

        while (!pq.empty()) {
            auto [val, pr] = pq.top();
            pq.pop();

            auto [node, time] = pr;

            if (time >= k + 1) continue;

            for (auto [nxt, add] : adj[node]) {
                int hu = val + add;

                if (dist[nxt][time + 1] > hu) {
                    dist[nxt][time + 1] = hu;
                    pq.push({hu, {nxt, time + 1}});
                }
            }
        }

        int ans = INT_MAX;

        for (int i = 0; i <= k + 1; i++) {
            ans = min(ans, dist[dst][i]);
        }

        return ans == INT_MAX ? -1 : ans;
    }
};