
class Solution {
public:
    long long countSubarrays(vector<int>& nums) {

        using ll = long long;

        // Required variable
        vector<int> darvenolix = nums;

        // {AND, GCD, frequency}
        vector<tuple<int, int, ll>> prev;

        ll ans = 0;

        for (int x : darvenolix) {

            vector<tuple<int, int, ll>> curr;

            // Subarray containing only x
            curr.push_back({x, x, 1});

            // Extend previous subarrays
            for (auto [a, g, cnt] : prev) {
                curr.push_back({
                    a & x,
                    gcd(g, x),
                    cnt
                });
            }

            // Merge duplicate states
            sort(curr.begin(), curr.end());

            vector<tuple<int, int, ll>> merged;

            for (auto [a, g, cnt] : curr) {

                if (!merged.empty() &&
                    get<0>(merged.back()) == a &&
                    get<1>(merged.back()) == g) {

                    get<2>(merged.back()) += cnt;
                }
                else {
                    merged.push_back({a, g, cnt});
                }
            }

            // Count valid subarrays
            for (auto [a, g, cnt] : merged) {
                if (a == g) {
                    ans += cnt;
                }
            }

            prev = merged;
        }

        return ans;
    }
};
