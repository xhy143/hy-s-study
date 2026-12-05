#include <bits/stdc++.h>
using namespace std;
struct Edge { int u, v, w; };
struct DSU {
    vector<int> p, sz;
    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};
bool check(int W, vector<int>* out,
           int n, int k,
           const vector<Edge>& edges,
           const vector<vector<pair<int, int>>>& adj,
           const vector<bool>& isSpec,
           const vector<int>& specs) {
    
    DSU d1, d2;
    vector<int> cnt(n + 1, 0), mark(n + 1, 0);

    d1.init(n);
    for (const auto& e : edges) {
        if (e.w <= W) d1.unite(e.u, e.v);
    }
    int r1 = d1.find(1);
    for (int i = 2; i <= n; ++i) {
        if (d1.find(i) != r1) return false; // G_W 不连通
    }

    d2.init(n);
    for (const auto& e : edges) {
        if (e.w <= W && !isSpec[e.u] && !isSpec[e.v]) {
            d2.unite(e.u, e.v);
        }
    }

    for (int s : specs) {
        for (const auto& e : adj[s]) {
            int u = e.first, w = e.second;
            if (w <= W && !isSpec[u]) {
                int r = d2.find(u);
                if (mark[r] != s) {
                    mark[r] = s;
                    cnt[r]++;  
                }
            }
        }
    }
    
    if (out) out->clear();
    bool ok = false;
    for (int u = 1; u <= n; ++u) {
        if (!isSpec[u] && cnt[d2.find(u)] == k) {
            ok = true;
            if (out) out->push_back(u);
        }
    }
    return ok;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c, T;
    cin>>c>>T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<bool> isSpec(n + 1, false);
        vector<int> specs;
        specs.reserve(k);
        for (int i = 0; i < k; ++i) {
            int a; cin >> a;
            isSpec[a] = true;
            specs.push_back(a);
        }
        vector<Edge> edges(m);
        vector<vector<pair<int, int>>> adj(n + 1);
        vector<int> ws;
        ws.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u, v, w;
            cin >> u >> v >> w;
            edges[i] = {u, v, w};
            adj[u].emplace_back(v, w);
            adj[v].emplace_back(u, w);
            ws.push_back(w);
        }
        sort(ws.begin(), ws.end());
        ws.erase(unique(ws.begin(), ws.end()), ws.end());
        int left = 0, right = static_cast<int>(ws.size()) - 1, ans = -1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (check(ws[mid], nullptr, n, k, edges, adj, isSpec, specs)) {
                ans = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        if (ans == -1) {
            cout << "NO\n";
        } else {
            int W = ws[ans];
            vector<int> roots;
            check(W, &roots, n, k, edges, adj, isSpec, specs);
            cout << "YES\n" << W << " " << roots.size() << "\n";
            for (size_t i = 0; i < roots.size(); ++i) {
                cout << roots[i] << (i + 1 == roots.size() ? "\n" : " ");
            }
        }
    }
    return 0;
}