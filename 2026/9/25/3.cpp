#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=1e9+7;
int dp[3001][3001];
signed main(){
    int d,t,m;
    cin>>d>>t>>m;
    dp[0][m]=1;
    for(int i=1;i<=t;i++){
        for(int j=0;j<=m;j++){
            int len=d+(m-j)-(i-(m-j));
            if(len>0){
                dp[i][j]=(dp[i-1][j]+dp[i-1][j+1])%mod;
            }
        }
    }
    cout<<dp[t][0]%mod;
}