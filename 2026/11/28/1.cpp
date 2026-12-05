#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e5+10,maxm=3.2e6+10;
int n,a[maxn],g[maxm][2],pos,ans;
void insert(int x){
    int u=0;
    for(int i=30;i>=0;i--){
        int c=x>>i&1;
        if(!g[u][c])g[u][c]=++pos;
        u=g[u][c];
    }
}
int query(int x){
    int u=0,res=0;
    for(int i=30;i>=0;i--){
        int c=x>>i&1;
        if(g[u][!c])u=g[u][!c],res|=1ll<<i;
        else u=g[u][c];
    }
    return res;
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i],insert(a[i]),ans=max(ans,query(a[i]));
    cout<<ans<<'\n';
    return 0;
}