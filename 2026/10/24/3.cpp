#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
int n;
int a[3001], b[3001];
long long ans = 0;
void dfs(int pos, int lst) {
    if (pos > n) {
        ans = (ans + 1) % MOD;
        return;
    }
    int st = max(a[pos], lst);
    for (int val = st; val <= b[pos]; ++val) {
        dfs(pos + 1, val);
    }
}
int main() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    dfs(1, 0); 
    cout << ans << "\n";
    return 0;
}