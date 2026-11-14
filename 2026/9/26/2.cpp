#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+100;
string str;
int n,m,dp[2][maxn];
int edge[maxn][12];
void up(int &a,int b){
    if(a==-1)a=b;
    else if(a>b)a=b;
}
signed main(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>str;
        for(int j=1;j<=m;j++){
            if(str[j-1]=='1'){
                edge[i][j]=1;
            }
        }
    }
    memset(dp,-1,sizeof(dp));
    dp[0][1]=0;
    for(int i=1;i<=n;i++)
        if(dp[0][i]!=-1)
            for(int j=1;j<=m;j++)
                if(edge[i][j]==1)
                    up(dp[0][i+j],dp[0][i]+1);
    dp[1][n]=0;
    for(int i=n;i>=1;i--)
        if(dp[1][i]!=-1)
            for(int j=1;j<=m;j++)
                if(i-j>=1&&edge[i-j][j]==1)
                    up(dp[1][i-j],dp[1][i]+1);
    for(int i=2;i<n;i++){
        int ans=-1;
        for(int j=1;j<m;j++){
            if(i-j<1)break;
            for(int k=j+1;k<=m;k++){
                if(i-j+k>n)break;
                if(edge[i-j][k]&&dp[0][i-j]!=-1&&dp[1][i-j+k]!=-1)up(ans,dp[0][i-j]+dp[1][i-j+k]+1);
            }
        }
        cout<<ans<<" ";
    }
    return 0;
}