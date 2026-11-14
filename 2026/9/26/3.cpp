#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=5100;
int dp[maxn][maxn],n,k,a[maxn],h[maxn],c[maxn];
signed main(){
    int t;
    cin>>t;
    while(t--){
        cin>>n>>k;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=k;i++){
            cin>>c[i];
        }
        for(int i=1;i<=k;i++){
            cin>>h[i];
        }
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++){
                dp[i][j]=1e16;
            }
        }
        a[0]=0;
        dp[1][0]=c[a[1]];
        for(int i=2;i<=n;i++){
            for(int j=0;j<i-1;j++){
                int add;
                if(a[i]==a[i-1])add=h[a[i]];
                else add=c[a[i]];
                dp[i][j]=min(dp[i][j],dp[i-1][j]+add);
                if(a[i]==a[j])add=h[a[i]];
                else add=c[a[i]];
                dp[i][i-1]=min(dp[i][i-1],dp[i-1][j]+add);
            }
        }
        int ans=1e18;
        for(int i=0;i<n;i++)ans=min(ans,dp[n][i]);
        cout<<ans<<endl;
    }
    return 0;
}