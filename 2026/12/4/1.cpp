#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e8,mod=1e9+7;
int fp(int a,int b){
    if(b==0)return 1;
    int p=fp(a,b/2);
    if(b%2==1)return p*p%mod*a%mod;
    return p*p%mod;
}
//c(m,n)=m!/(m-n)!n!
signed main(){
    int n,m;
    cin>>m>>n;
    if(m>n){
        cout<<0;
        return 0;
    }
    int a = 1, b = 1, c = 1;
    for (int i = 1; i <= n - 1; i++) {
        a = a * i;
        a %= mod;
    }
    for (int i = 1; i <= m - 1; i++) {
        b = b * i;
        b %= mod;
    }
    for (int i = 1; i <= n - m; i++) {
        c = c * i;
        c %= mod;
    }
    b=fp(b,mod-2);
    c=fp(c,mod-2);
    cout<<a*b%mod*c%mod;
    return 0;
}