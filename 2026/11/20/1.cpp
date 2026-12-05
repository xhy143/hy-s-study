#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e5+10,mod=998244353;
int n,m,ans=1,dep[maxn];
vector<int>g[maxn];
void dfs(int u,int fa,int deep){
    if(dep[u]!=0){
        int d=deep-dep[u];
        if(d<=0)return;
        (ans*=d)%=mod;
        return;
    }
    dep[u]=deep;
    for(auto v:g[u]){
        if(v==fa)continue;
        dfs(v,u,deep+1);
    }
}
signed main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0,1);
    cout<<ans%mod<<endl;
}