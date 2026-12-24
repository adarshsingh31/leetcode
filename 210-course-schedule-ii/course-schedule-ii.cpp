class Solution {
public:
    vector<int> pathvis, vis;
    stack<int> st;
    bool dfs(int node, vector<vector<int>>& adj) {
        vis[node] = 1;
        pathvis[node] = 1;

        for (auto it : adj[node]) {
            if (vis[it] == 0) {
                if (dfs(it, adj)) {
                    return true;
                }
            } else if (pathvis[it] == 1) {
                return true;
            }
        }

        st.push(node);
        pathvis[node] = 0;
        return false;
    }

    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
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
                    return {};
                }
            }
        }
        vector<int>hu;
        while(!(st.empty())){
            hu.push_back(st.top());
            st.pop();
        }
        reverse(hu.begin(),hu.end());
return hu;
        
    }
};