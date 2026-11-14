#include<bits/stdc++.h>
using namespace std;
const int MAXN = 3005;
vector<int> g[MAXN];
int n, k;
int ans = 0;
int bfs_count(int s, int lim, int ban = -1) {
    vector<int> dist(n + 1, -1);
    queue<int> q;
    dist[s] = 0;
    q.push(s);
    int cnt = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (dist[u] <= lim) cnt++;
        for (int v : g[u]) {
            if (v == ban) continue;
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return cnt;
}
int main() {
    freopen("tree.in", "r", stdin);
    freopen("tree.out", "w", stdout);
    cin >> n >> k;
    vector<pair<int,int>> edges;
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
        edges.push_back({u, v});
    }
    
    if (k % 2 == 0) {
        int r = k / 2;
        for (int c = 1; c <= n; c++) {
            ans = max(ans, bfs_count(c, r));
        }
    } else {
        int r = (k - 1) / 2;
        for (auto e : edges) {
            int u=e.first,v=e.second;
            int cnt_u = bfs_count(u, r, v);  
            int cnt_v = bfs_count(v, r, u);   
            ans = max(ans, cnt_u + cnt_v);
        }
    }
    
    cout << n - ans << endl;
    return 0;
}