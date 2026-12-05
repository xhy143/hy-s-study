#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
int n,q;
vector<int>g[maxn];
int lca[maxn][20],dep[maxn],lg[maxn];
void dfs(int x,int fa){
    for(int i=1;i<=18;i++){
        lca[x][i]=lca[lca[x][i-1]][i-1];
    }
    for(int y:g[x]){
        if(y==fa)continue;
        lca[y][0]=x;
        dep[y]=dep[x]+1;
        dfs(y,x);
    }
}
