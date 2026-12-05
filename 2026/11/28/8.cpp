#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<ll> L(N), P(N);
    for (int i = 0; i < N; i++) {
        cin >> L[i] >> P[i];
    }
    vector<ll> dp(N + 1, INF);
    dp[0] = 0;
    for (int i = 0; i < N - 1; i++) {
        vector<ll> now(N + 1, INF);
        for (int k = 0; k <= i; k++) {  
            if (dp[k] == INF) continue;
            ll cur = dp[k];
            int level = 1 + k;
            now[k] = min(now[k], cur);
            if (L[i] <= level) {
                now[k + 1] = min(now[k + 1], cur + P[i]);
            }
        }
        dp = move(now);
    }
    ll ans = INF;
    for (int k = 0; k <= N - 1; k++) {
        if (dp[k] == INF) continue;
        int level = 1 + k;
        if (L[N - 1] <= level) {
            ans = min(ans, dp[k] + P[N - 1]);
        }
    }
    if (ans == INF) cout << -1 << "\n";
    else cout << ans << "\n";
    return 0;
}