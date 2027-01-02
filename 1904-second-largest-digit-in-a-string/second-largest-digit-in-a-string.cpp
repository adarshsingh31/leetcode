class Solution {
public:
    int secondHighest(string s) {
        int n = s.size();
        vector<int> hash(10, 0);

        for (int i = 0; i < n; i++) {
            if (!isalpha(s[i])) {
                hash[s[i] - '0']++;
            }
        }
        bool hu = true;
        for (int i = 9; i >= 0; i--) {
            if (hu == false && hash[i] > 0) {
                return i;
            }
            if (hash[i] > 0) {
                hu = false;
            }
            
        }
        return -1;
    }
};