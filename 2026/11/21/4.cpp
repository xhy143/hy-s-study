#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+10;
struct edge{
    int v,w;
};
vector<edge>g[maxn];
int t,n,siz[maxn];
long long ans1,ans2;
void dfs(int u,int fa){
    siz[u]=1;
    for(edge e:g[u]){
        int v=e.v,w=e.w;
        if(v==fa)continue;
        dfs(v,u);
        siz[u]+=siz[v];
        if(siz[v]%2==1)ans1+=w;
        ans2+=1ll*min(siz[v],n-siz[v])*w;
    }
}
void solve(){
    cin>>n;
    n*=2;
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<n;i++){
        int u,v,w;
        cin>>u>>v>>w;
        g[u].push_back({v,w});
        g[v].push_back({u,w});
    }
    ans1=ans2=0;
    dfs(1,0);
    cout<<ans1<<' '<<ans2<<endl;
    return;
}
signed main(){
    cin>>t;
    while(t--)solve();
    return 0;
}