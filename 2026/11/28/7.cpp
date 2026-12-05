#include<bits/stdc++.h>
using namespace std;
const int maxn=3e5+10;
int n,a[maxn],s,t,last[maxn*2];
vector<int>prime;
bool vis[maxn*2];
int minp[maxn];
vector<int>g[maxn];
map<int,int>mp;
void init(){
    vis[1]=1;
    for(int i=2;i<maxn;i++){
        if(!vis[i]){
            prime.push_back(i);
            mp[i]=prime.size();
            minp[i]=i;
        }
        for(int j:prime){
            if(1LL*i*j>=maxn)break;
            vis[i*j]=1;
            minp[i*j]=j;
            if(i%j==0)break;
        }
    }
}
void bfs(){
    queue<int>q;
    q.push(s);
    memset(vis,false,sizeof(vis));
    vis[s]=1;
    last[s]=-1;
    bool flag=false;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        if(u==t){
            flag=1;
            break;
        }
        for(int v:g[u]){
            if(vis[v])continue;
            vis[v]=1;
            last[v]=u;
            q.push(v);
        }
    }
    if(!flag){
        cout<<-1<<endl;
        return;
    }
    vector<int>ans;
    while(t!=s){
        ans.push_back(t);
        t=last[t];
    }
    ans.push_back(s);
    cout<<ans.size()/2+1<<endl;
    for(int i=ans.size()-1;i>=0;i--){
        if(ans[i]<=n)cout<<ans[i]<<' ';
    }
    cout<<endl;
}
signed main(){
    init();
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    cin>>s>>t;
    for(int i=1;i<=n;i++){
        int temp=a[i];
        while(temp>1){
            int j=minp[temp];
            int id=n+mp[j];
            g[i].push_back(id);
            g[id].push_back(i);
            while(temp%j==0)temp/=j;
        }
    }
    bfs();
    return 0;
}