class Solution {
public:
    vector<vector<bool>> pacfic, atlantic;
    vector<vector<int>> vis;
    int timer = 0;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    bool isvalid(int nx, int ny) {
        return nx >= 0 && ny >= 0 && nx < vis.size() && ny < vis[0].size();
    }

    bool dfs(vector<vector<int>>& heights, int i, int j,
             vector<vector<bool>>& ocean) {
        if (ocean[i][j])
            return true;

        vis[i][j] = timer;

        for (int k = 0; k < 4; k++) {
            int nx = i + dx[k];
            int ny = j + dy[k];

            if (isvalid(nx, ny) && heights[i][j] >= heights[nx][ny]) {
                if (ocean[nx][ny]) {
                    return ocean[i][j] = true;
                }
                if (vis[nx][ny] != timer && dfs(heights, nx, ny, ocean)) {
                    return ocean[i][j] = true;
                }
            }
        }

        return false;
    }

    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int n = heights.size();
        int m = heights[0].size();

        pacfic = vector<vector<bool>>(n, vector<bool>(m, false));
        atlantic = vector<vector<bool>>(n, vector<bool>(m, false));
        vis = vector<vector<int>>(n, vector<int>(m, 0));

        for (int i = 0; i < n; i++) {
            pacfic[i][0] = true;
            atlantic[i][m - 1] = true;
        }

        for (int k = 0; k < m; k++) {
            pacfic[0][k] = true;
            atlantic[n - 1][k] = true;
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (!pacfic[i][j]) {
                    timer++;
                    dfs(heights, i, j, pacfic);
                }
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (!atlantic[i][j]) {
                    timer++;
                    dfs(heights, i, j, atlantic);
                }
            }
        }

        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (pacfic[i][j] && atlantic[i][j]) {
                    ans.push_back({i, j});
                }
            }
        }

        return ans;
    }
};
