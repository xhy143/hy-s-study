#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e5+10;
struct edge{
    int v,w;
};
vector<edge>g[maxn];
set<int>s;
int n,a,b;
void dfs1(int u,int fa,int x){
    if(u==b)return;
    s.insert(x);
    for(auto e:g[u]){
        if(e.v==fa)continue;
        dfs1(e.v,u,e.w^x);
    }
}
bool dfs2(int u,int fa,int x){
    if(s.count(x)&&u!=b)return 1;
    for(auto e:g[u]){
        if(e.v==fa)continue;
        bool flag=dfs2(e.v,u,x^e.w);
        if(flag)return 1;
    }
    return false;
}
void solve(){
    cin>>n>>a>>b;
    for(int i=1;i<=n;i++)g[i].clear();
    s.clear();
    for(int i=1;i<n;i++){
        int u,v,w;
        cin>>u>>v>>w;
        g[u].push_back({v,w});
        g[v].push_back({u,w});
    }
    dfs1(a,0,0);
    if(dfs2(b,0,0))cout<<"YES";
    else cout<<"NO";
    cout<<endl;
    return;
}
signed main(){
    int t;
    cin>>t;
    while(t--)solve();
    return 0;
}