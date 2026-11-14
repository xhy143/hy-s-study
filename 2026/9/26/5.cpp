#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+10;
long long dp[maxn][25];
int n,k,x,a[maxn];
signed main(){
    int t;
    cin>>t;
    while(t--){
        cin>>n>>k>>x;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=0;i<=n;i++)for(int j=0;j<=k;j++)dp[i][j]=1e16;
        dp[0][0]=0;
        long long res=0;
        for(int i=1;i<=n;i++)for(int j=max(0,k-n+i);j<=min(k,i);j++){
            if(j<i)dp[i][j]=max(dp[i][j],max(0ll,dp[i-1][j])+a[i]-x);
            if(j>0)dp[i][j]=max(dp[i][j],max(0ll,dp[i-1][j-1])+a[i]+x);
            res=max(res,dp[i][j]);
        }
        cout<<res<<endl;
    }//0.3 0.05
    return 0;
}