#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    vector<vector<pair<int,int>>> groups(Q + 1);
    for (int i = 0; i < Q; ++i) {
        int L, R, X;
        cin >> L >> R >> X;
        groups[X].push_back({L, R});
    }
    vector<int> diff(N + 2, 0);
    for (int x = 1; x <= Q; ++x) {
        if (groups[x].empty()) continue;
        sort(groups[x].begin(), groups[x].end());
        int curL = groups[x][0].first;
        int curR = groups[x][0].second;
        for (size_t i = 1; i < groups[x].size(); ++i) {
            int L = groups[x][i].first;
            int R = groups[x][i].second;
            if (L <= curR + 1) {
                curR = max(curR, R);
            } else {
                diff[curL] += 1;
                diff[curR + 1] -= 1;
                curL = L;
                curR = R;
            }
        }
        diff[curL] += 1;
        diff[curR + 1] -= 1;
    }
    int cur = 0;
    for (int i = 1; i <= N; ++i) {
        cur += diff[i];
        if (i > 1) cout << ' ';
        cout << cur;
    }
    cout << '\n';
    return 0;
}