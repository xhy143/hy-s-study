#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int maxn=2e5+10,mod=998244353;
int a[maxn],n,dp[maxn],dpsum,k,sum[maxn];
map<int,int>mp;
signed main(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++)sum[i]=sum[i-1]+a[i];
    dp[0]=1;dpsum=1;
    mp[0]=1;
    for(int i=1;i<=n;i++){
        int presum=sum[i]-k,val=dpsum;
        if(mp.find(presum)!=mp.end()){
            val-=mp[presum];
            val=(val%mod+mod)%mod;
        }
        dp[i]=val;
        (dpsum+=val)%=mod;
        int p=mp[sum[i]];
        mp[sum[i]]=(p+dp[i])%mod;
    }
    cout<<dp[n];
}