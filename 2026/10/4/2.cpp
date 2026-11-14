#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pli pair<ll,int>

const int MAXN = 20005;
const ll INF = 1e18;

struct Rule {
    int t;
    int other;
};

int main() {
    //freopen("gift.in", "r", stdin);
    //freopen("gift.out", "w", stdout);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        
        vector<ll> dp(n + 1);
        priority_queue<pli, vector<pli>, greater<pli> > pq;
        
        for (int i = 1; i <= n; i++) {
            cin >> dp[i];
            pq.push({dp[i],i});
        }
        vector<vector<Rule> > rule(n + 1);
        
        for (int i = 0; i < m; i++) {
            int t, u, v;
            cin >> t >> u >> v;
            Rule r1; r1.t = t; r1.other = v;
            Rule r2; r2.t = t; r2.other = u;
            rule[u].push_back(r1);
            rule[v].push_back(r2);
        }
        
        vector<bool> vis(n + 1, false);
        
        while (!pq.empty()) {
            pli top = pq.top(); pq.pop();
            ll d = top.first;
            int x = top.second;
            
            if (vis[x]) continue;
            vis[x] = true;
            dp[x] = d;
            
            for (int i = 0; i < (int)rule[x].size(); i++) {
                int t = rule[x][i].t;
                int other = rule[x][i].other;
                if (vis[other]) {
                    ll new_d = dp[x] + dp[other];
                    if (new_d < dp[t]) {
                        dp[t] = new_d;
                        pq.push(make_pair(dp[t], t));
                    }
                }
            }
        }
        
        cout << dp[1] << endl;
    }
    return 0;
}