#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
const int MAXN = 500005;
ll a[MAXN];
ll dp[MAXN];
ll sumdp[MAXN];
int pc[MAXN],pre[MAXN];
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        for (int i = 1; i <= n; ++i){
            cin >> a[i];
            pc[i] = __builtin_popcountll(a[i]);
        }
        int last = 0;
        for (int i = 1; i <= n; ++i){
            pre[i] = last;
            if (a[i] != 0)
                last = i;
        }
        dp[0] = 0;
        sumdp[0] = 0;
        for (int r = 1; r <= n; ++r){
            if (a[r] == 0){
                dp[r] = (r == 1 ? 1 : dp[r - 1]);
                sumdp[r] = (sumdp[r - 1] + dp[r]) % MOD;
                continue;
            }
            ll s = 0;
            int p = 0;
            ll ways = 1;
            int k = r;
            while (k > 0){
                ll cur = (ll)p + pc[k]-__builtin_popcountll(s + a[k]);
                if (cur > 1)break;
                if (cur == 1){
                    ways += dp[k];
                    ways %= MOD;
                    int lnz = pre[k];
                    ll zero = sumdp[k - 1] - sumdp[lnz];
                    if (zero < 0)
                        zero += MOD;
                    ways += zero;
                    ways %= MOD;
                }
                s += a[k];
                p += pc[k];
                k = pre[k];
            }
            dp[r] = ways;
            sumdp[r] = (sumdp[r - 1] + dp[r]) % MOD;
        }
        cout << sumdp[n] << '\n';
    }
    return 0;
}