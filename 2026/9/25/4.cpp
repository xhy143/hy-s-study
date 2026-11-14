#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int fpow(int a,int b){
    if(b==0)return 1;
    int p=fpow(a,b/2)%mod;
    if(b%2==1)return p * p % mod * a % mod;
    return p*p%mod;
}
int f(int a, int b) {
    int A = fpow(a+1, b);
    int B = fpow(a, b);
    int C = fpow(a-1, b);
    int t = (A - 2*B % mod + C) % mod;
    return (t + mod) % mod;   
}
vector<pair<long long, int>> fact(long long k) {
    vector<pair<long long, int>> fac;  
    for (long long p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            int e = 0;
            while (k % p == 0) {
                k /= p;
                e++;
            }
            fac.push_back({p, e});
        }
    }
    if (k > 1) {         
        fac.push_back({k, 1});
    }
    return fac;
}
signed main(){
    int q;
    cin>>q;
    while(q--){
        int x,y,n;
        cin>>x>>y>>n;
        int k=y/x;
        int ans=1;
        vector<pair<int,int>> fa=fact(k);
        for(pair<int,int> p:fa){
            int e=p.second;
            (ans*=f(e,n))%=mod;
        }
        cout<<ans%mod<<endl;
    }
}