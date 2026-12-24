class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();

        vector<vector<int>> adj(n);
        vector<int> indeg(n, 0);

        // Reverse the graph
        for(int i = 0; i < n; i++) {
            for(int c : graph[i]) {
                adj[c].push_back(i);
                indeg[i]++;
            }
        }

        queue<int> qu;

        for(int i = 0; i < n; i++) {
            if(indeg[i] == 0) {
                qu.push(i);
            }
        }

        vector<int> ans;

        while(!qu.empty()) {
            int x = qu.front();
            qu.pop();

            ans.push_back(x);

            for(auto it : adj[x]) {
                indeg[it]--;

                if(indeg[it] == 0) {
                    qu.push(it);
                }
            }
        }

        sort(ans.begin(), ans.end());

        return ans;
    }
};