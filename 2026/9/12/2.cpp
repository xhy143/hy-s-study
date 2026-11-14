#include<bits/stdc++.h>
using namespace std;
const int p=998244353,maxn=3e5+10;
int n,fac[maxn],inv[maxn];
long long ans=1;
int fpow(int a,int x){
    if(x==0)return 1;
    long long e=fpow(a,x/2);
    if(x%2==1)return 1LL*e*e%p*a%p;
    else return e*e%p;
}
int c(int n,int m){
    return (1LL*fac[n]*inv[n-m]%p)*inv[m]%p;
}
int main(){
    cin>>n;
    fac[0]=1;
    for(int i=1;i<=(n/3);i++){
        fac[i]=1LL*fac[i-1]*i%p;
    }
    inv[n/3]=fpow(fac[n/3],p-2);
    for(int i=(n/3)-1;i>=0;i--){
        inv[i]=1LL*inv[i+1]*(i+1)%p;
    }
    for(int i=1;i<=(n/3);i++){
        int x,y,z;
        cin>>x>>y>>z;
        int cnt=0;
        int minn=min(min(x,y),z);
        if(minn==x)cnt++;
        if(minn==y)cnt++;
        if(minn==z)cnt++;
        ans=ans*cnt%p;
    }
    ans=ans*c(n/3,n/6)%p;
    cout<<ans<<endl;
}