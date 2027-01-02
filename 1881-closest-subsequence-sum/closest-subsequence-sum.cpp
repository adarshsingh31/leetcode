
class Solution {
public:
    int minAbsDifference(vector<int>& nums, int goal) {
        int n = nums.size();
        int mid = n / 2;

        vector<int> left, right;

        // Generate left subset sums
        for (int mask = 0; mask < (1 << mid); mask++) {
            int sum = 0;

            for (int j = 0; j < mid; j++) {
                if (mask & (1 << j)) {
                    sum += nums[j];
                }
            }

            left.push_back(sum);
        }

        // Generate right subset sums
        int rem = n - mid;

        for (int mask = 0; mask < (1 << rem); mask++) {
            int sum = 0;

            for (int j = 0; j < rem; j++) {
                if (mask & (1 << j)) {
                    sum += nums[mid + j];
                }
            }

            right.push_back(sum);
        }

        sort(right.begin(), right.end());

        int ans = INT_MAX;

        for (int x : left) {
            int target = goal - x;

            auto it = lower_bound(
                right.begin(), right.end(), target
            );

            // Check element >= target
            if (it != right.end()) {
                ans = min(ans, abs(x + *it - goal));
            }

            // Check element < target
            if (it != right.begin()) {
                --it;
                ans = min(ans, abs(x + *it - goal));
            }
        }

        return ans;
    }
};
