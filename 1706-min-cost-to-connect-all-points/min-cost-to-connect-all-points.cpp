
class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();

        vector<int> dist(n, INT_MAX);
        vector<int> vis(n, 0);

        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        pq.push({0, 0});

        int sum = 0;

        while (!pq.empty()) {
            auto [wt, node] = pq.top();
            pq.pop();

            if (vis[node]) continue;

            vis[node] = 1;
            sum += wt;

      
            for (int i = 0; i < n; i++) {
                if (!vis[i]) {
                    int d = abs(points[node][0] - points[i][0]) +
                            abs(points[node][1] - points[i][1]);

                    if (d < dist[i]) {
                        dist[i] = d;
                        pq.push({d, i});
                    }
                }
            }
        }

        return sum;
    }
};
