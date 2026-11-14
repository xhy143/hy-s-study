#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> h(n);
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            cin >> h[i];
            sum += h[i];
        }
        vector<vector<long long> > d(2, vector<long long>(n, 0));
        for (int tp = 0; tp <= 1; tp++) {
            stack<pair<int, int> > st; 
            for (int i = 0; i < n; i++) {
                while (!st.empty() && st.top().first > h[i] - i) {
                    st.pop();
                }
                int j = max(-1, i - h[i]);
                if (!st.empty()) {
                    j = max(j, st.top().second);
                }
                long long len = (long long)(i - j);
                d[tp][i] = len * h[i] - len * (len - 1) / 2;
                if (j >= 0 && len < h[i]) {
                    d[tp][i] += d[tp][j];
                }
                st.push(make_pair(h[i] - i, i));
            }
            reverse(h.begin(), h.end());
        }
        reverse(d[1].begin(), d[1].end());
        long long ans = (long long)1e18;
        for (int i = 0; i < n; i++) {
            long long cur = sum - d[0][i] - d[1][i] + 2LL * h[i];
            ans = min(ans, cur);
        }
        cout << ans << '\n';
    }
    return 0;
}