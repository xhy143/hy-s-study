#include<bits/stdc++.h>
using namespace std;
const int mod=998244353,maxn=2e5+10;
int n,dp[maxn][2],a[maxn],b[maxn];
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i]>>b[i];
    }
    dp[1][0]=dp[1][1]=1;
    for(int i=2;i<=n;i++){
        dp[i][0]=dp[i][1]=0;
        if(a[i-1]!=a[i]){
            dp[i][0]+=dp[i-1][0];
        }
        if(a[i-1]!=b[i]){
            dp[i][1]+=dp[i-1][0];
        }
        if(b[i-1]!=a[i]){
            dp[i][0]+=dp[i-1][1];
        }
        if(b[i-1]!=b[i]){
            dp[i][1]+=dp[i-1][1];
        }
        dp[i][0]%=mod;
        dp[i][1]%=mod;
    }
    int ans=dp[n][0];
    (ans+=dp[n][1])%=mod;
    cout<<ans<<endl;
}