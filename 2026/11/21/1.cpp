#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+10;
vector<int>g[maxn];
int n,k;
struct node{
    int dep,siz,id;
}a[maxn];
void dfs(int u,int fa){
    a[u].siz=1;
    for(int v:g[u]){
        if(v==fa)continue;
        a[v].dep=a[u].dep+1;
        dfs(v,u);
        a[u].siz+=a[v].siz;
    }
}
bool cmp(const node&a,const node&b){return (a.dep-a.siz+1)>(b.dep-b.siz+1);}
signed main(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)a[i].id=i;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    a[1].dep=0;
    dfs(1,0);
    sort(a+1,a+1+n,cmp);
    long long ans=0;
    for(int i=1;i<=k;i++){
        ans+=(a[i].dep-a[i].siz+1);
    }
    cout<<ans<<endl;
}