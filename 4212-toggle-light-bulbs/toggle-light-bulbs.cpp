class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool>hu(101,false);
        vector<int>arr;
        for(int i=0;i<bulbs.size();i++){
            hu[bulbs[i]]=!hu[bulbs[i]];
        }
        for(int i=0;i<101;i++){
            if(hu[i]==true){
                arr.push_back(i);
            }
        }
        return arr;
    }
};