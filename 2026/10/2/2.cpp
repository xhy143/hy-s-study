#include<bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<int> g[MAXN];
int indeg[MAXN];
int dp[MAXN];   

int main() {
    freopen("path.in", "r", stdin);
    freopen("path.out", "w", stdout);
    
    int n, m;
    cin >> n >> m;
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        indeg[v]++;
    }
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) {
            q.push(i);
            dp[i] = 0;  
        }
    }
    
    int ans = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            dp[v] = max(dp[v], dp[u] + 1);
            if (--indeg[v] == 0) {
                q.push(v);
            }
        }
        ans = max(ans, dp[u]);
    }
    
    cout << ans << endl;
    return 0;
}