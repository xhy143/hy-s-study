#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2010;
int n,a,b,c,dis[maxn],w[maxn][maxn];
bool vis[maxn];
signed main(){
    memset(dis,0x3f,sizeof(dis));
    memset(w,0x3f,sizeof(w));
    cin>>n>>a>>b>>c;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            int x;
            cin>>x;
            w[i][j]=x*a;
            w[i+n][j+n]=b*x+c;
        }
        w[i][i+n]=0;
    }
    dis[1]=0;
    for(int i=1;i<=n*2;i++){
        int u=-1;
        for(int j=1;j<=n*2;j++)if(!vis[j]&&(u==-1||dis[j]<dis[u])) u=j;
        vis[u]=1;
        for(int v=1;v<=n*2;v++){
            if(!vis[v]&&dis[v]>dis[u]+w[u][v]){
                dis[v]=dis[u]+w[u][v];
            }
        }
    }
    cout<<min(dis[n],dis[n*2])<<endl;
}