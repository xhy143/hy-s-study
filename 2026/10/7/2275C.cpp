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
        cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        unordered_map<ll, vector<int>> g ;
        for (int x = 1; x <= n - 4; ++x) {
            ll v = (ll)a[x] + a[x + 2] - a[x + 4];
            g [v].push_back(x);
        }
        ll ans = 0;
        for (auto &kv : g ) {
            vector<int> &vec = kv.second;
            int k = vec.size();
            if (k < 2) continue;
            unordered_set<int> st(vec.begin(), vec.end());
            ll total = (ll)k * (k - 1) / 2;
            ll cnt2 = 0, cnt4 = 0;
            for (int x : vec) {
                if (st.count(x + 2)) cnt2++;
                if (st.count(x + 4)) cnt4++;
            }
            ans += total - cnt2 - cnt4;
        }
        cout << ans << '\n';
    }
    return 0;
}