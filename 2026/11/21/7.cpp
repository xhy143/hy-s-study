#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int x, y, m;
        cin >> x >> y >> m;
        string s;
        cin >> s;
        vector<pair<int, int>> dp;
        dp.push_back(make_pair(x, y));
        int ans = x + y;
        for (int i = 0; i < m; i++) {
            vector<pair<int, int>> nxt;
            for (int j = 0; j < dp.size(); j++) {
                int cnt1 = dp[j].first;
                int cnt2 = dp[j].second;
                
                if (s[i] == '+') {
                    if (cnt2 > 0) {
                        nxt.push_back(make_pair(cnt1, cnt2 + 1));
                    }
                    if (cnt1 > 0) {
                        nxt.push_back(make_pair(cnt1 - 1, cnt2 + 1));
                    }
                } else {
                    if (cnt2 > 0) {
                        nxt.push_back(make_pair(cnt1 + 1, cnt2 - 1));
                    }
                    if (cnt1 > 0) {
                        nxt.push_back(make_pair(cnt1 - 1, cnt2));
                    }
                }
            }
            if (nxt.empty()) break;
            sort(nxt.begin(), nxt.end());
            nxt.erase(unique(nxt.begin(), nxt.end()), nxt.end());
            for (int j = 0; j < nxt.size(); j++) {
                ans = max(ans, nxt[j].first + nxt[j].second);
            }
            dp = nxt;
        }
        cout << ans << '\n';
    }
    return 0;
}