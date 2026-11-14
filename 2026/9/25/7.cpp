#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=1e9+7;
int ans=0,a[100001];
int n,pre[100001];
int fpow(int a,int b){
    if(b==0)return 1;
    int p=fpow(a,b/2);
    if(b%2==0)return p*p%mod;
    return p*p%mod*a%mod;
}
signed main(){
    int n;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    int sum=0;
    for(int i=1;i<=n;i++){
        sum^=a[i];
		if(n>i)ans+=sum*2*fpow(3,n-i-1);
        else ans+=sum;
		ans%=mod;
    }
    cout<<ans;
    return 0;
}