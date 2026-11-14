#include<bits/stdc++.h>
using namespace std;
#define ull unsigned long long
const int maxn=2e5+10;
const ull mask=std::mt19937_64(time(nullptr))();
ull Hash[maxn];
vector<int>v[maxn];
int n,dp[maxn];
ull shift(ull x){x^=mask,x^=x<<13,x^=x>>7,x^=x<<17,x^=mask;return x;}
void dfs(int x,int fa){
    Hash[x]=1;
    dp[x]=0;
    ull xors=0;
    int cnt=0;
    for(auto y:v[x]){
        if(y==fa)continue;
        dfs(y,x);
        Hash[x]+=shift(Hash[y]);
        xors^=Hash[y];
        cnt++;
    }
    if(cnt%2==0)dp[x]=(!xors);
    else {
        for(auto y:v[x]){
            if(y==fa)continue;
            if(xors==Hash[y])dp[x]|=dp[y];
        }
    }
}
signed main(){
    int T;
    cin>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++)v[i].clear();
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs(1,0);
        if(dp[1])cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
}