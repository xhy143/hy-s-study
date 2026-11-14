#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e5+10,inf=4e18;
int n,d,t,a[maxn],dp[maxn];
signed main(){
    freopen("collector.in","r",stdin);
    freopen("collector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(__null);
    int T;
    cin>>T;
    while(T--){
        cin>>n>>d>>t;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        sort(a+1,a+n+1);
        a[0]=0;
        dp[0]=0;
        int p=0;
        int mn=inf;
        for(int i=1;i<=n;i++){
            while(p<i&&2*(a[i]-a[p+1])>=t){
                mn=min(mn,dp[p]-2*a[p+1]);
                p++;
            }
            dp[i]=dp[p]+t;
            if(mn!=inf){
                dp[i]=min(dp[i],2*a[i]+mn);
            }
        }
        cout<<dp[n]+d<<endl;
    }
}