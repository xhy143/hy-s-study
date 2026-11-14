#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll inf = 0x3f3f3f3f3f3f3f3fLL;

int c, n, m, d, q;
ll w[500001];
vector<pair<int, ll> > e[500001];
ll dis[501][501];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    memset(dis, 0x3f, sizeof(dis));
    cin >> c >> n >> m >> d >> q;

    for (int i = 1; i <= m; i++) cin >> w[i];

    for (int i = 1; i <= n; i++){
        int k;
        cin >> k;
        for (int j = 1; j <= k; j++){
            int a, t;
            cin >> a >> t;
            e[a].push_back(make_pair(i, (ll)t));
        }
    }

    for (int i = 1; i <= n; i++) dis[i][i] = 0;

    for (int u = 1; u <= m; u++){
        for (size_t p1 = 0; p1 < e[u].size(); p1++){
            int i  = e[u][p1].first;
            ll t1  = e[u][p1].second;
            for (size_t p2 = 0; p2 < e[u].size(); p2++){
                int j  = e[u][p2].first;
                ll t2  = e[u][p2].second;
                if (t1 + t2 < dis[i][j]) dis[i][j] = t1 + t2;
            }
        }
    }

    for (int k = 1; k <= n; k++){
        for (int i = 1; i <= n; i++){
            if (dis[i][k] == inf) continue;
            for (int j = 1; j <= n; j++){
                ll nd = dis[i][k] + dis[k][j];
                if (nd < dis[i][j]) dis[i][j] = nd;
            }
        }
    }

    while (q--){
        int x, y;
        cin >> x >> y;
        ll ans = inf;
        for (size_t p1 = 0; p1 < e[x].size(); p1++){
            int i  = e[x][p1].first;
            ll t1  = e[x][p1].second;
            for (size_t p2 = 0; p2 < e[y].size(); p2++){
                int j  = e[y][p2].first;
                ll t2  = e[y][p2].second;
                ll cur = t1 + t2 + dis[i][j];
                if (cur < ans) ans = cur;
            }
        }
        cout << ans + w[x] + w[y] << "\n";
    }

    return 0;
}