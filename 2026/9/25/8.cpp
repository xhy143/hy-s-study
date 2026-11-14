#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1001,mod=1e9+7;
int c[maxn][maxn],n,dp[maxn][maxn];
int fp(int a,int b){
    if(b==0)return 1;
    int u=fp(a,b/2);
    if(b%2==1)return u*u%mod*a%mod;
    return u*u%mod;
}
signed main(){
    int ans=0;
    cin>>n;
    for(int i=0;i<=n;i++){
        c[i][0]=c[i][i]=1;
        for(int j=1;j<=i;j++){
            c[i][j]=(c[i-1][j]+c[i-1][j-1])%mod;
        }
    }
    dp[0][0]=dp[1][1]=1;
    for(int i=2;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(j>=i)dp[i][j]=c[j][i]*fp(i-1,j-i)%mod;
            for(int k=0;k<=j;k++){
                if(i!=k)(dp[i][j]+=(c[j][k]*dp[i-1][j-k]))%=mod;
            }
        }
    }
    cout<<dp[n][n]<<endl;
}