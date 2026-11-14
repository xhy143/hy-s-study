#include<bits/stdc++.h>
using namespace std;
int dy[]={1,0,-1,0};
int dx[]={0,1,0,-1};
int vis[1001][1001];
signed main(){
    freopen("explore.in","r",stdin);
    freopen("explore.out","w",stdout);
    int t;
    cin>>t;
    while(t--){
        int n,m,d,k,x,y;
        memset(vis,0,sizeof(vis));
        cin>>n>>m>>k>>x>>y>>d;
        char g[1001][1001];
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                cin>>g[i][j];
            }
        }
        vis[x][y]=1;
        int ans=0;
        while(k--){
            int x1=x+dx[d],y1=y+dy[d];
            if (1<=x1 && x1<=n && 1<=y1 && y1<=m && g[x1][y1]=='.') {
                x=x1;
                y=y1;
            }
            else d=(d+1)%4;
            vis[x][y]=1;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                ans+=vis[i][j];
            }
        }
        cout<<ans<<endl;
    }
}