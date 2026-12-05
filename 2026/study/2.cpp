#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e5+10,mod=1e9+7;
int t,n,m;
vector<int>g[maxn];
int p[maxn],siz[maxn];
vector<int>num;
void dfs(int u,int fa){
    siz[u]=1;
    for(int v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
        num.push_back(1LL*siz[v]*(n-siz[v]));
        siz[u]+=siz[v];
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    num.clear();
    dfs(1,0);
    sort(num.begin(),num.end(),greater<int>());
    cin>>m;
    for(int i=1;i<=m;i++)cin>>p[i];
    sort(p+1,p+m+1,greater<int>());
    if(m>(n-1)){
        int res=1;
        for(int i=1;i<=m-n+1;i++){
            res=res*p[i]%mod;
        }
        int ans=0;
        int pos=m-n+1;
        for(int i=0;i<=n-1;i++){
            res=res*p[++pos]%mod;
            (ans+=(res*num[i]%mod))%=mod;
            res=1;
        }
        cout<<ans<<endl;
    }
    else{
        int ans=0,res;
        for(int i=0;i<n-1;i++){
            if(i>=m)res=1;
            else res=p[i+1];
            (ans+=(res*num[i]%mod))%=mod;
        }
        cout<<ans<<endl;
    }
}
signed main(){
    cin>>t;
    while(t--)solve();
    return 0;
}