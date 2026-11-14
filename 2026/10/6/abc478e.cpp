#include<bits/stdc++.h>
using namespace std;
const int N = 2e5+5;
int n,qt,rd[N],scc,bl[N],low[N],dfn[N],top,flag = 1,v[N],vis[N];
struct edge{
    int to,f;
};
vector<edge> g[N],t[N];
stack<int> s;
queue<int> q;
void topsort(){
    for(int i=1;i<=n;i++){
        if(rd[i] == 0){
            q.push(i);
            v[i] = 1;
        }
    }
    while(!q.empty()){
        int x = q.front();
        q.pop();
        for(int i=0;i<t[x].size();i++){
            int y = t[x][i].to;
            int opt = t[x][i].f;
            if(opt == 1) v[y] = max(v[y],v[x]+1);
            else v[y] = max(v[y],v[x]);
            rd[y]--;
            if(rd[y] == 0) q.push(y);
        }
    }
}
void tarjan(int x){
    vis[x] = 1;
    s.push(x);
    dfn[x] = low[x] = ++top;
    for(int i=0;i<g[x].size();i++){
        int y = g[x][i].to;
        int opt = g[x][i].f;
        if(opt == 0){
            // cout<<x<<" "<<y<<endl;
            if(dfn[y] == 0){
                tarjan(y);
                low[x] = min(low[x],low[y]);
            }else if(vis[y]) low[x] = min(low[x],dfn[y]);
        }
    }
    if(low[x] == dfn[x]){
        int y;
        scc++;
        do{
            y = s.top();
            s.pop();
            vis[y] = 0;
            bl[y] = scc;
        }while(!s.empty() && y != x);
    }
}
int main(){
    cin>>n>>qt;
    while(qt--){
        int x,y,opt;
        cin>>opt>>x>>y;
        g[x].push_back({y,opt});
    }
    for(int i=1;i<=n;i++){//缩点
        if(dfn[i] == 0){
            tarjan(i);
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=0;j<g[i].size();j++){
            int x = bl[i], y = bl[g[i][j].to];
            int opt = g[i][j].f;
            if(!(x == y && opt == 0)){
                t[x].push_back({y,opt});
                rd[y]++;
            }
        }
    }
    topsort();
    for(int i=1;i<=n;i++){ // 如果有入度，存在环
        if(rd[i] != 0) flag = 0;
    }
    if(flag){
        cout<<"Yes\n";
        for(int i=1;i<=n;i++) cout<<v[bl[i]]<<" ";
    }else{
        cout<<"No\n";
    }
    return 0;
}
