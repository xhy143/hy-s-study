#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const int maxn = 2e5 + 10;
int n, x[maxn], y[maxn];
ll sumx[maxn], sumy[maxn];
ll K;
ll cal(int *a, ll *sum, int d) {
    int pos = 1;
    ll res = 1e18 + 10;
    for (int i = 1; i <= n; i++) {
        while (pos <= n && a[pos] <= a[i] + d) pos++;
        ll val = 1ll * (i - 1) * a[i] - sum[i - 1];
        val += sum[n] - sum[pos - 1] - 1ll * (n - pos + 1) * (a[i] + d);
        res = min(res, val);
    }
    pos = n;
    for (int i = n; i >= 1; i--) {
        while (pos >= 1 && a[pos] >= a[i] - d) pos--;
        ll val = sum[n] - sum[i] - 1ll * (n - i) * a[i];
        val += 1ll * pos * (a[i] - d) - sum[pos];
        res = min(res, val);
    }
    return res;
}

bool check(int d) {
    ll minx = cal(x, sumx, d);
    ll miny = cal(y, sumy, d);
    return minx + miny <= K;
}

int main() {
    cin >> n >> K;
    for (int i = 1; i <= n; i++)
        cin >> x[i] >> y[i];
    sort(x + 1, x + n + 1);
    sort(y + 1, y + n + 1);
    for (int i = 1; i <= n; i++) {
        sumx[i] = sumx[i - 1] + x[i];
        sumy[i] = sumy[i - 1] + y[i];
    }

    int l = 0, r = 1e9 + 1, ans = 1e9 + 1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        }
        else l = mid + 1;
    }
    check(ans);
    cout << ans << '\n';
    return 0;
}