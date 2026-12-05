#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int maxn=2e5+10;
int n,m,s,q;
int dist[maxn],vis[maxn];
vector<pair<int,int>>g[maxn];
void dij(int st){
    for(int i=1;i<=n;i++)dist[i]=1e18,vis[i]=0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
    dist[st]=0,pq.push(make_pair(0,st));
    while(!pq.empty()){
        int u=pq.top().se;pq.pop();
        if(vis[u])continue;
        vis[u]=1;
        for(auto e:g[u]){
            int v=e.fi,w=e.se;
            if(dist[u]+w<dist[v])dist[v]=dist[u]+w,pq.push(make_pair(dist[v],v));
        }
    }
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    cin>>n>>m>>s>>q;
    for(int i=1,u,v,w;i<=m;i++)cin>>u>>v>>w,g[u].emplace_back(make_pair(v,w)),g[v].emplace_back(make_pair(u,w));
    dij(s);
    while(q--){
        int h;cin>>h;
        cout<<dist[h]<<'\n';
    }
    return 0;
}
