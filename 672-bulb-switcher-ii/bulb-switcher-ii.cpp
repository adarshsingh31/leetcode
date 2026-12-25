class Solution {
public:
    vector<bool> ischange(vector<bool>& arr, int k) {
        int n = arr.size();

        if (k == 1) {
            for (int i = 1; i < n; i++) {
                arr[i] = !arr[i];
            }
        } 
        else if (k == 2) {
            for (int i = 2; i < n; i += 2) {
                arr[i] = !arr[i];
            }
        } 
        else if (k == 3) {
            for (int i = 1; i < n; i += 2) {
                arr[i] = !arr[i];
            }
        } 
        else {
            for (int i = 1; i < n; i = 3 * i + 1) {
                arr[i] = !arr[i];
            }
        }

        return arr;
    }

    int flipLights(int n, int presses) {

        if(presses==0){
            return 1;
        }
        vector<bool> isset(n + 1, true);

        queue<pair<vector<bool>, int>> qu;
        qu.push({isset, 0});

        while (!qu.empty()) {
            int sz = qu.size();
            int val = -1;

            set<vector<bool>> st;

            for (int i = 0; i < sz; i++) {
                auto it = qu.front();

                vector<bool> hu = it.first;
                val = it.second;

                for (int k = 1; k <= 4; k++) {
                    vector<bool> arr = ischange(hu, k);
                    st.insert(arr);
                }

                qu.pop();
            }

            for (auto it : st) {
                qu.push({it, val + 1});
            }

            if (val + 1 == presses) {
                return qu.size();
            }
        }

        return -1;
    }
};