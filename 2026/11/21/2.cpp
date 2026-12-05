#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
vector<int>g[maxn];
int leafn,m=0,n,deg[maxn],root,dep[maxn];
void dfs(int u,int fa){
    if(deg[u]==1)leafn++;
    bool g_l=false;
    for(auto v:g[u]){
        if(deg[v]==1)g_l=true;
        if(v==fa)continue;
        dep[v]=dep[u]+1;
        dfs(v,u);
    }
    if(g_l)m++;
}
signed main(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].emplace_back(u);
        deg[u]++,deg[v]++;
    }
    for(int i=1;i<=n;i++)if(deg[i]==1){root=i;break;}
    dep[root]=0;
    dfs(root,0);
    bool ise=0;
    for(int i=1;i<=n;i++){
        if(deg[i]==1&&dep[i]%2==1){ise=1;break;}
    }
    if(!ise)cout<<1<<' ';
    else cout<<"3 ";
    cout<<(n-1)-leafn+m<<endl;
    return 0;
}