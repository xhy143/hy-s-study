#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (1LL << 60);
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    ll ans = a[n] - a[1];
    ll mn = INF;
    ll best = 0;
    for (int i = 2; i < n; ++i)
    {
        best = max(best, a[i] - mn);
        mn = min(mn, a[i]);
    }
    ans += best;
    ll d = 0;
    for (int i = 2; i < n; ++i)d = max(d, a[i] - a[i + 1]);
    ans = max(ans, a[n] - a[1] + d);
    cout << ans << '\n';
    return 0;
}