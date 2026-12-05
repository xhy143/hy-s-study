#include<bits/stdc++.h>
using namespace std;
const int maxn=1e6+10,maxm=2e6+10,mod=100003;
int n,m,dis[maxn],cnt[maxn],q[maxn];
vector<int>g[maxn];
int main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    cin>>n>>m;
    for(int i=1,x,y;i<=m;i++){
        cin>>x>>y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    memset(dis,-1,sizeof dis);
    dis[1]=0,cnt[1]=1;
    int l=1,r=0;
    q[++r]=1;
    while(l<=r){
        int u=q[l++];
        for(int v:g[u]){
            if(dis[v]==-1){
                dis[v]=dis[u]+1;
                cnt[v]=cnt[u];
                q[++r]=v;
            }
            else if(dis[v]==dis[u]+1){
                (cnt[v]+=cnt[u])%=mod;
            }
        }
    }
    for(int i=1;i<=n;i++)cout<<cnt[i]<<'\n';
    return 0;
}
