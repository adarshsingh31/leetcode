class Solution {
public:
    vector<int> vis, pathvis, safe;

    bool dfs(vector<vector<int>>& graph, int node) {
        vis[node] = 1;
        pathvis[node] = 1;

        for (int x : graph[node]) {

            if (vis[x] == 0) {
                if (dfs(graph, x)) {
                    return true;
                }
            }
            else if (pathvis[x] == 1) {
                return true;
            }
        }

        pathvis[node] = 0;
        safe[node] = 1;

        return false;
    }

    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();

        vis.assign(n, 0);
        pathvis.assign(n, 0);
        safe.assign(n, 0);

        for (int i = 0; i < n; i++) {
            if (vis[i] == 0) {
                dfs(graph, i);
            }
        }

        vector<int> ans;

        for (int i = 0; i < n; i++) {
            if (safe[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};