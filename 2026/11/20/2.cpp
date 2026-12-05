#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1001,inf=1e12;
struct edge{
	int v,lst,w;
};
vector<edge>g[maxn];
int n,m,q;
int dis[maxn][maxn];
bool vis[maxn][maxn];
void djstl(int st){
    priority_queue<pair<int,int>>pq;
    dis[st][st]=inf;
    pq.push({inf,st});
    while(!pq.empty()){
        pair<int,int> now=pq.top();
        pq.pop();
        int u=now.second;
        if(vis[st][u])continue;
        vis[st][u]=1;
        for(auto y:g[u]){
            int w=min(y.lst,dis[st][u]-y.w);
            if(dis[st][y.v]<w){
                dis[st][y.v]=w;
                if(!vis[st][y.v]){
                    pq.push({dis[st][y.v],y.v});
                }
            }
        }
    }
}
signed main(){
    cin>>n>>m>>q;
    memset(dis, -1, sizeof(dis));
    for(int i=1;i<=m;i++){
        int u,v,l,t;
        cin>>u>>v>>l>>t;
        g[v].push_back({u,l,t});
    }
    for(int i=1;i<=n;i++){
		djstl(i);
	}
	while(q--){
		int x,y,s;
		cin>>x>>y>>s;
		if(dis[y][x]>=s){
			cout<<"Yes\n";
		}
		else{
			cout<<"No\n";
		}
	}
}