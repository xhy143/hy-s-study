#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        ll k;
        cin >> n >> k;
        vector<ll> a(n), b(n), c(n);
        ll min_sum = LLONG_MAX, max_sum = LLONG_MIN;
        for (int i = 0; i < n; ++i) {
            cin >> a[i] >> b[i] >> c[i];
            ll sum = a[i] + b[i] + c[i];
            min_sum = min(min_sum, sum);
            max_sum = max(max_sum, sum);
        }

        // 检查函数：判断能否在 k 次操作内使所有 sum >= S
        auto check = [&](ll S) -> bool {
            ll ops = 0;
            for (int i = 0; i < n; ++i) {
                ll sum = a[i] + b[i] + c[i];
                if (sum >= S) continue;
                // 如果三个数全相等，无法增加总和
                if (a[i] == b[i] && b[i] == c[i]) return false;
                ops += S - sum;
                if (ops > k) return false;
            }
            return ops <= k;
        };

        // 二分答案
        ll lo = min_sum, hi = max_sum + k;
        while (lo < hi) {
            ll mid = lo + (hi - lo + 1) / 2;
            if (check(mid)) lo = mid;
            else hi = mid - 1;
        }

        cout << lo << '\n';
    }

    return 0;
}