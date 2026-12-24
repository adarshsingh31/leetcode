class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {

        vector<int> indeg(n + 1);
        vector<vector<int>> adj(n + 1);
        vector<int> dp(n + 1, 0);

        for (auto &r : relations) {
            adj[r[0]].push_back(r[1]);
            indeg[r[1]]++;
        }

        queue<int> qu;

        for (int i = 1; i <= n; i++) {
            if (indeg[i] == 0) {
                qu.push(i);
                dp[i] = time[i - 1];
            }
        }

        int ans = 0;

        while (!qu.empty()) {
            int node = qu.front();
            qu.pop();

            ans = max(ans, dp[node]);

            for (int x : adj[node]) {

                dp[x] = max(dp[x], dp[node] + time[x - 1]);

                indeg[x]--;

                if (indeg[x] == 0) {
                    qu.push(x);
                }
            }
        }

        return ans;
    }
};