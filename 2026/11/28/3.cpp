#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int maxn=1e5+10;
int n,m,a,b,ans;
int c[maxn],d[maxn],f[maxn];
vector<pair<int,int>>g[maxn];
void dij(int s,int *dis){
    for(int i=1;i<=n;i++)dis[i]=1e18;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>q;
    dis[s]=0,q.push(make_pair(0,s));
    while(!q.empty()){
        pair<int,int>now=q.top();q.pop();
        int u=now.se;
        if(now.fi>dis[u])continue;
        for(auto e:g[u]){
            int v=e.fi,w=e.se;
            if(dis[u]+w<dis[v])dis[v]=dis[u]+w,q.push(make_pair(dis[v],v));
        }
    }
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    cin>>n>>m>>a>>b;
    for(int i=1;i<=n;i++)cin>>c[i];
    for(int i=1,u,v,w;i<=m;i++)cin>>u>>v>>w,g[u].emplace_back(make_pair(v,w)),g[v].emplace_back(make_pair(u,w));
    dij(a,d);
    for(int i=1;i<=n;i++)f[i]=-1;
    priority_queue<pair<int,int>>q;
    f[b]=d[b],q.push(make_pair(f[b],b));
    while(!q.empty()){
        pair<int,int>now=q.top();q.pop();
        int u=now.se,bu=now.fi;
        if(bu<f[u])continue;
        for(auto e:g[u]){
            int v=e.fi,w=e.se;
            if(w<bu&&min(bu-w,d[v])>f[v]){
                f[v]=min(bu-w,d[v]);
                q.push(make_pair(f[v],v));
            }
        }
    }
    for(int i=1;i<=n;i++)if(f[i]>0)ans+=c[i];
    cout<<ans<<'\n';
    return 0;
}