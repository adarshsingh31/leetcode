class Solution {
public:
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    int n;

    bool isvalid(int i, int j) {
        return i >= 0 && j >= 0 && i < n && j < n;
    }

    int swimInWater(vector<vector<int>>& grid) {
        n = grid.size();

        vector<vector<int>> dis(n, vector<int>(n, INT_MAX));

        priority_queue<
            tuple<int, int, int>,
            vector<tuple<int, int, int>>,
            greater<tuple<int, int, int>>
        > pq;

        dis[0][0] = grid[0][0];
        pq.push({grid[0][0], 0, 0});

        while (!pq.empty()) {

            auto [val, i, j] = pq.top();
            pq.pop();

            if (i == n - 1 && j == n - 1) {
                return val;
            }

            if (val > dis[i][j]) continue;

            for (int k = 0; k < 4; k++) {

                int nx = i + dx[k];
                int ny = j + dy[k];

                if (isvalid(nx, ny)) {

                    int newVal = max(val, grid[nx][ny]);

                    if (dis[nx][ny] > newVal) {

                        dis[nx][ny] = newVal;

                        pq.push({newVal, nx, ny});
                    }
                }
            }
        }

        return -1;
    }
};