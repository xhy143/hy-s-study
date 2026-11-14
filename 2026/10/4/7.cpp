#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll INF = 1e18;
struct Item {
    ll p, u, c;
};
bool cmp(Item a,Item b){
    return a.c<b.c;
}
int main() {
    int n;
    ll X, K;
    cin >> n >> X >> K;
    
    vector<Item> items(n);
    for (int i = 0; i < n; i++) {
        cin >> items[i].p >> items[i].u >> items[i].c;
    }
    sort(items.begin(), items.end(),cmp);
    vector<ll> f(X + 1, 0);
    vector<ll> g(X + 1);
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && items[j].c == items[i].c) j++;
        for (int t = 0; t <= X; t++) g[t] = -INF;
        for (int t = i; t < j; t++) {
            ll p = items[t].p, u = items[t].u;
            for (int cost = X; cost >= p; cost--) {
                if (f[cost - p] != -INF) {
                    g[cost] = max(g[cost], f[cost - p] + u + K);
                }
                if (g[cost - p] != -INF) {
                    g[cost] = max(g[cost], g[cost - p] + u);
                }
            }
        }
        for (int t = 0; t <= X; t++) {
            f[t] = max(f[t], g[t]);
        }
        i = j;
    }
    cout << f[X] << endl;
    return 0;
}