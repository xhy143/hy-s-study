#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int maxn=2e5+10,maxm=5e5+10,inf=0x3f3f3f3f3f3f3f3f;
int n,m,k,u[maxm],v[maxm],w[maxm],s[maxn],dis1[maxn],dis2[maxn],bel1[maxn],bel2[maxn];
bool vis[maxn];
vector<pair<int,int>>g[maxn],rg[maxn];
void djstl(vector<pair<int,int>>*e,int *dis,int *bel){
    memset(vis,0,sizeof vis);
    for(int i=1;i<=n;i++)dis[i]=inf;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
    for(int i=1;i<=k;i++){
        dis[s[i]]=0;
        bel[s[i]]=s[i];
        pq.push(make_pair(0,s[i]));
    }
    while(!pq.empty()){
        int x=pq.top().se;
        pq.pop();
        if(vis[x])continue;
        vis[x]=1;
        for(pair<int,int>p:e[x]){
            int y=p.fi,ww=p.se;
            if(dis[y]>dis[x]+ww){
                dis[y]=dis[x]+ww;
                bel[y]=bel[x];
                pq.push(make_pair(dis[y],y));
            }
        }
    }
}
void solve(){
    cin>>n>>m>>k;
    for(int i=1;i<=n;i++)g[i].clear(),rg[i].clear();
    for(int i=1;i<=m;i++){
        cin>>u[i]>>v[i]>>w[i];
        g[u[i]].push_back(make_pair(v[i],w[i]));
        rg[v[i]].push_back(make_pair(u[i],w[i]));
    }
    for(int i=1;i<=k;i++)cin>>s[i];
    sort(s+1,s+k+1);
    for(int i=1;i<k;i++)if(s[i]==s[i+1]){cout<<0<<endl;return;}
    djstl(g,dis1,bel1);
    djstl(rg,dis2,bel2);
    int ans=inf;
    for(int i=1;i<=m;i++)if(bel1[u[i]]!=bel2[v[i]])ans=min(ans,dis1[u[i]]+w[i]+dis2[v[i]]);
    cout<<ans<<endl;
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    int t;
    cin>>t;
    while(t--)solve();
    return 0;
}