#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first 
#define se second
const int maxn=505,maxm=5e5+10;
int c,n,m,d,q,mp[maxn][maxn],w[maxm];
vector<pair<int,int>>g[maxm];
signed main(){
    cin>>c>>n>>m>>d>>q;
    for(int i=1;i<=m;i++)cin>>w[i];
    for(int i=1,k;i<=n;i++){
        cin>>k;
        for(int j=1,a,t;j<=k;j++){
            cin>>a>>t;
            g[a].emplace_back(make_pair(i,t));
        }
    }
    memset(mp,0x3f,sizeof mp);
    for(int i=1;i<=n;i++)mp[i][i]=0;
    for(int i=1;i<=m;i++){
        for(pair<int,int> e:g[i]){
            int xl1=e.fi,t1=e.se;
            for(pair<int,int>d:g[i]){
                int xl2=d.fi,t2=d.se;
                if(xl1!=xl2){
                    mp[xl1][xl2]=min(mp[xl1][xl2],t1+t2);
                }
            }
        }
    }
    for(int k=1;k<=n;k++)for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)mp[i][j]=min(mp[i][j],mp[i][k]+mp[k][j]);
    for(int i=1,x,y;i<=q;i++){
        cin>>x>>y;
        int ans=0x3f3f3f3f3f3f3f3f;
        for(pair<int,int> e:g[x]){
            int xl1=e.fi,t1=e.se;
            for(pair<int,int>d:g[y]){
                int xl2=d.fi,t2=d.se;
                ans=min(ans,t1+mp[xl1][xl2]+t2);
            }
        }
        cout<<w[x]+w[y]+ans<<'\n';
    }
    return 0;
}