#include<bits/stdc++.h>
using namespace std;
const int p=998244353,maxn=2e5+100;
int n,k,a[maxn],vis[maxn*3],fac[maxn*3],inv[maxn*3];
long long res;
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
    cin>>n>>k;
    fac[0]=1;
    for(int i=1;i<=n+k-1;i++){
        fac[i]=1LL*fac[i-1]*i%p;
    }
    inv[n+k-1]=fpow(fac[n+k-1],p-2);
    for(int i=(n+k-2);i>=0;i--){
        inv[i]=1LL*inv[i+1]*(i+1)%p;
    }
    for(int i=1;i<=n;i++){
        cin>>a[i];
        vis[a[i]]=1;
    }
    int need=1;
    res=0;
    for(int i=0;i<=n+k-1;i++){
        if(need>k)break;
        res=(res+c(k-need+i,i))%p;
        if(!vis[i])need++;
    }
    cout<<res<<endl;
}