#include <bits/stdc++.h>
using namespace std;
struct post {
    int l, r;
    int hi, dn;
};
void solve() {
    int N, M;
    cin >> N >> M;

    vector<vector<int>> g(N, vector<int>(M));
    unordered_map<int, post> mp;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cin >> g[i][j];
            int id = g[i][j];
            if (id != 0) {
                if (mp.find(id) == mp.end()) {
                    mp[id] = {i, i, j, j};
                } else {
                    mp[id].l = min(mp[id].l, i);
                    mp[id].r = max(mp[id].r, i);
                    mp[id].hi = min(mp[id].hi, j);
                    mp[id].dn = max(mp[id].dn, j);
                }
            }
        }
    }
    unordered_set<int> pst;
    for (auto& pair : mp) {
        pst.insert(pair.first);
    }
    while (!pst.empty()) {
        bool found = false;
        int rm = -1;
        for (int id : pst) {
            post b = mp[id];
            bool flag = true;
            for (int r = b.l; r <= b.r && flag; ++r) {
                for (int c = b.hi; c <= b.dn; ++c) {
                    if (g[r][c] != 0 && g[r][c] != id) {
                        flag = false;
                        break;
                    }
                }
            }
            if (flag) {
                found = true;
                rm = id;
                break;
            }
        }
        if (!found) {
            cout << "hehe\n";
            return;
        }
        post b = mp[rm];
        for (int r = b.l; r <= b.r; ++r) {
            for (int c = b.hi; c <= b.dn; ++c) {
                g[r][c] = 0;
            }
        }
        pst.erase(rm);
    }
    cout << "ok\n";
}

int main() {
    freopen("post.in", "r", stdin);
    freopen("post.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    if (cin >> T) {
        while (T--) {
            solve();
        }
    }
    return 0;
}