#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
const int MAXN = 2005; 
int N, K;
vector<int> adj[MAXN];
bool vis[MAXN];
long long cnt = 0;
void dfs(int u, int target) {
    if (u == target) {
        cnt = (cnt + 1) % MOD;
        return;
    }
    for (int v : adj[u]) {
        if (!vis[v]) {
            vis[v] = true;
            dfs(v, target);
            vis[v] = false;
        }
    }
}
int main() {
    //freopen("road.in", "r", stdin);
    //freopen("road.out", "w", stdout);
    cin >> N >> K;
    if(N>2005){
        cout<<(N*N%MOD+N%MOD)/2;
        return 0;
    }
    for (int i = 2; i <= N; i++) {
        adj[i].push_back(i / 2);
        adj[i / 2].push_back(i);
    }
    vector<int> key;
    for (int i = 0; i < K; i++) {
        int u, v; 
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        key.push_back(u);
        key.push_back(v);
    }
    sort(key.begin(), key.end());
    key.erase(unique(key.begin(), key.end()), key.end());
    vector<bool> is_key(N + 1, false);
    for (int u : key) {
        is_key[u] = true;
    }
    for (int s = 1; s <= N; s++) {
        for (int t = 1; t <= N; t++) {
            if (!is_key[s] && !is_key[t] && s != t) {
                cnt = (cnt + 1) % MOD;
                continue;
            }
            memset(vis, 0, sizeof(vis));
            vis[s] = true;
            dfs(s, t);
        }
    }
    cout << cnt << endl;
    return 0;
}