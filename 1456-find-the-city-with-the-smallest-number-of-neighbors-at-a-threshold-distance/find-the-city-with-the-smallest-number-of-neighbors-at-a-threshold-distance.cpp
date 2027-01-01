class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>> dp(n, vector<int>(n, INT_MAX));

        for (int i = 0; i < n; i++) {
            dp[i][i] = 0;
        }

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];
            int w = e[2];

            dp[u][v] = w;
            dp[v][u] = w;
        }

        for (int via = 0; via < n; via++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {

                    if (dp[i][via] != INT_MAX && dp[via][j] != INT_MAX) {
                        dp[i][j] = min(dp[i][j],
                                       dp[i][via] + dp[via][j]);
                    }
                }
            }
        }

        vector<int> cnt(n, 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && dp[i][j] <= distanceThreshold) {
                    cnt[i]++;
                }
            }
        }

        int mn = *min_element(cnt.begin(), cnt.end());

        for (int i = n - 1; i >= 0; i--) {
            if (cnt[i] == mn) {
                return i;
            }
        }

        return -1;
    }
};