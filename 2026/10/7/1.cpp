#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
    freopen("painter.in", "r", stdin);
    freopen("painter.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    vector<int> sum(n + 1, 0);
    vector<int> pos(n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        sum[i] = sum[i - 1] + a[i];
        pos[i] = pos[i - 1] + max(0ll, a[i]);
    }
    int totpos = pos[n];
    int ans = 0;
    for (int l = 1; l + k - 1 <= n; ++l)
    {
        int r = l + k - 1;
        int out = totpos - (pos[r] - pos[l - 1]);
        int cksum = sum[r] - sum[l - 1];
        int gx = out + max(0ll, cksum);
        ans = max(ans, gx);
    }

    cout << ans << '\n';

    return 0;
}
