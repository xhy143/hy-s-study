#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+10;
vector<int>g[maxn];
int n,m,a[maxn],U[maxn],V[maxn],fa[maxn],f[maxn];
int st,ed;
int find(int x){
    if(fa[x]==x)return x;
    return fa[x]=find(fa[x]);
}
int merge(int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    fa[x]=y;
}
int dfs(int u){
    if(u==ed)return f[u]=1;
    if(f[u]!=-1)return f[u];
    int ans=0;
    for(int v:g[u]){
        int val=dfs(v);
        if(val)ans=max(ans,val+1);
    }
    return ans;
}
signed main(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)fa[i]=i; `
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++){cin>>U[i]>>V[i];if(a[U[i]]==a[V[i]])merge(U[i],V[i]);}
    for(int i=1;i<=m;i++){
        int x=find(U[i]),y=find(V[i]);
        if(x==y)continue;
        if(a[x]<a[y])g[x].push_back(y);
        else g[y].push_back(x);
    }
    memset(f,-1,sizeof(f));
    st-find(1);ed=find(n);
    cout<<dfs(st)<<endl;
}