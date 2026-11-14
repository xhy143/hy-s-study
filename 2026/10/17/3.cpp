#include<bits/stdc++.h>
#define fi first
#define se second
#define int long long
using namespace std;
struct edge{
    int v,w;
};
struct state{
    int ms,mm;
    bool operator<(const state&oth)const{
        if(ms!=oth.ms)return ms<oth.ms;
        return mm>oth.mm;
    }
    bool operator==(const state&oth)const{
        return (ms==oth.ms)&&(mm==oth.mm);
    }
};
struct node{
    int v,best;
    state s;
    bool operator<(const node&oth)const{
        return s<oth.s;
    }
    bool operator>(const node&oth)const{
        return oth.s<s;
    }
};
const int maxn=810;
vector<edge>g[maxn];
bool vis[maxn][maxn];
int t,n,m,p,W[maxn];
state dp[maxn][maxn];
priority_queue<node,vector<node>,greater<node> >pq;
signed main(){
    cin>>t;
    while(t--){
        cin>>n>>m>>p;
        for(int i=1;i<=n;i++)g[i].clear();
        for(int i=1;i<=n;i++)cin>>W[i];
        for(int i=1;i<=m;i++){
            int x,y,w;
            cin>>x>>y>>w;
            g[x].push_back({y,w});
        }
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)dp[i][j]={(int)1e18,0},vis[i][j]=0;
        int ans=1e18;
        while(!pq.empty())pq.pop();
        dp[1][1]={0,p};
        pq.push({1,1,dp[1][1]});
        while(!pq.empty()){
            node now=pq.top();pq.pop();
            int x=now.v,xb=now.best;
            if(vis[x][xb])continue;
            vis[x][xb]=1;
            if(x==n)ans=min(ans,now.s.ms);
            for(edge&e:g[x]){
                int cost=e.w;
                int y=e.v,yb;
                state ns;
                if(now.s.mm<cost){
                    int cnt=(cost-now.s.mm+W[xb]-1)/W[xb];
                    ns.ms=now.s.ms+cnt;
                    ns.mm=now.s.mm+1LL*cnt*W[xb]-cost;
                }
                else{
                    ns.mm=now.s.mm-cost;
                    ns.ms=now.s.ms;
                }
                if(W[y]>=W[xb])yb=y;
                else yb=xb;
                if(ns<dp[y][yb]){
                    dp[y][yb]=ns;
                    node nn;
                    nn.v=y;
                    nn.best=yb;
                    nn.s=ns;
                    pq.push(nn);
                }
            }
        }
        if(ans==(int)1e18)cout<<-1<<endl;
        else cout<<ans<<endl;
    }
    return 0;
}