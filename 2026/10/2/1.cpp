#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1005;
vector<int> g[MAXN];
bool blocked[MAXN];   
bool vis[MAXN];
int n, m;
bool dfs(int u, int t) {
    if (u == t) return true;
    vis[u] = true;
    for (int v : g[u]) {
        if (blocked[v] || vis[v]) continue;
        if (dfs(v, t)) return true;
    }
    return false;
}
bool connected(int u, int v) {
    memset(vis, 0, sizeof(vis));
    return dfs(u, v);
}
int main() {
    freopen("connect.in", "r", stdin);
    freopen("connect.out", "w", stdout);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int u, v;
    cin >> u >> v;
    memset(blocked, 0, sizeof(blocked));
    if (!connected(u, v)) {
        cout << -1 << endl;
        return 0;
    }
    int ans = 0;
    for (int z = 1; z <= n; z++) {
        if (z == u || z == v) continue;
        blocked[z] = true;
        memset(vis, 0, sizeof(vis));
        if (!dfs(u, v)) {
            ans++;   
        }
        blocked[z] = false;
    }
    
    cout << ans << endl;
    return 0;
}