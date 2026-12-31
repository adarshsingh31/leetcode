class Solution {
public:
#define ll long long
    ll const MOD = 1e9 + 7;

    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int, int>>> adj(n);

        for (int i = 0; i < roads.size(); i++) {
            adj[roads[i][0]].push_back({roads[i][1], roads[i][2]});
            adj[roads[i][1]].push_back({roads[i][0], roads[i][2]});
        }

        vector<ll> dis(n, LLONG_MAX);
        dis[0] = 0;

        vector<ll> dp(n, 0);
        dp[0] = 1;

        priority_queue<pair<ll, int>, vector<pair<ll, int>>,
                       greater<pair<ll, int>>> pq;

        pq.push({0, 0});

        while (!pq.empty()) {
            auto [val, node] = pq.top();
            pq.pop();

            if (val > dis[node]) continue;

            for (auto [nxt, add] : adj[node]) {
                ll hu = val + add;

                if (dis[nxt] == hu) {
                    dp[nxt] = (dp[nxt] + dp[node]) % MOD;
                }
                else if (dis[nxt] > hu) {
                    dis[nxt] = hu;
                    pq.push({hu, nxt});
                    dp[nxt] = dp[node];
                }
            }
        }

        return dp[n - 1];
    }
};