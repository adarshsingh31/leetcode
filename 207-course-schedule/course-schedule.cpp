class Solution {
public:
    vector<int> pathvis, vis;

    bool dfs(int node, vector<vector<int>>& adj) {
        vis[node] = 1;
        pathvis[node] = 1;

        for (auto it : adj[node]) {
            if (vis[it] == 0) {
                if (dfs(it, adj)) {
                    return true;
                }
            }
            else if (pathvis[it] == 1) {
                return true;
            }
        }

        pathvis[node] = 0;
        return false;
    }

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        int n = numCourses;

        vis.assign(n, 0);
        pathvis.assign(n, 0);

        vector<vector<int>> adj(n);

        for (int i = 0; i < prerequisites.size(); i++) {
            adj[prerequisites[i][0]].push_back(prerequisites[i][1]);
        }

        for (int i = 0; i < n; i++) {
            if (vis[i] == 0) {
                if (dfs(i, adj)) {
                    return false;
                }
            }
        }

        return true;
    }
};