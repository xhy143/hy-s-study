#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e5+10;
int f[maxn],up[maxn][21],n,depth[maxn],mx[maxn];
void dfs() {
    mx[0] = 0;  
    depth[0] = 0;
    up[0][0] = 0;
    for (int i = 1; i < n; i++) {
        int fa = f[i];
        depth[i] = depth[fa] + 1;
        up[i][0] = fa;
        mx[i] = max(mx[fa], i); 
        for (int j = 1; j <= 20; j++) {
            up[i][j] = up[up[i][j-1]][j-1];
        }
    }
}
int lca(int u,int v){
    if(depth[u]<depth[v])swap(u,v);
    int c=depth[u]-depth[v];
    for(int i=0;i<=20;i++){
        if(c&(1<<i)){
            u=up[u][i];
        }
    }
    if(u==v)return u;
    for(int i=20;i>=0;i--){
        if(up[u][i]!=up[v][i]){
            u=up[u][i],v=up[v][i];
        }
    }
    return up[u][0];
}
signed main(){
    cin>>n;
    for(int i=1;i<n;i++){
        cin>>f[i];
    }
    f[0]=0;
    dfs();
    int q;
    cin>>q;
    while(q--){
        int m;
        int hz;
        cin>>m;
        cin>>hz;
        for(int i=1;i<m;i++){
            int p;
            cin>>p;
            hz=lca(hz,p);
        }
        cout<<mx[hz]<<endl;
    }
}