class Solution {
public:
#define ll long long
    ll const MOD = 1e9 + 7;
    ll power(ll x, ll y) {
        if (y == 0) {
            return 1;
        }
      

        if (y % 2 == 1) {
            return (x * power(x, y - 1)) % MOD;
        }

        ll half = power(x, y / 2);
        return (half * half) % MOD;
    }
    int maximumPowerValue(int n) {

        ll ans = 0;
        ll l = -1;
        ll r = -1;
          long double pre = -1e18;
        for (int i = 0; i <= n; i++) {
            int x = i;
            int y = n - i;
            long double val = y * log((long double) x);
            if (val > pre) {
                pre = val;
                l = x;
                r = y;
            }
        }
        return power(l,r);
    }
};