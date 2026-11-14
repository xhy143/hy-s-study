#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int n,c[10001],fac[1001],inv[1001],dp[1001];
int fp(int a,int b){
    if(b==0)return 1;
    int p=fp(a,b/2)%mod;
    return(b%2==0?p*p%mod:p*p%mod*a%mod);
}
void init(){
    fac[0]=1;
    for(int i=1;i<=n;i++){
        fac[i]=fac[i-1]*i%mod;
    }
    inv[n]=fp(fac[n],mod-2);
    for(int i=n-1;i>=0;i--)inv[i]=inv[i+1]*(i+1)%mod;
    return;
}
int C(int n,int m){
    return (fac[n]*inv[m]%mod*inv[n-m])%mod;
}
signed main(){
    cin>>n;
    init();
    for(int i=1;i<=26;i++)cin>>c[i];
    dp[0]=1;
    for(int i=1;i<=26;i++){
        for(int j=n;j>=1;j--){
            for(int k=1;k<=c[i];k++){
                if(k>j)break;
                dp[j]+=dp[j-k]*C(j,k)%mod;
                dp[j]%=mod;
            }
        }
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        (ans+=dp[i])%=mod;
    }
    cout<<ans<<endl;
    return 0;
}