#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t;
void solve(){
    int a,b;
    cin>>a>>b;
    if(a>b)swap(a,b);
    int d=b-a;
    if(d==0){
        cout<<a<<'\n';
        return;
    }
    int k0=(a+d-1)/d;
    int ans=d*k0*(k0+1);
    for(int i=1;i*i<=d;i++)if(d%i==0)for(int j=0;j<2;j++){
        int g=j?d/i:i,m=d/g,k=(a+g-1)/g;
        if(k*(g*k+d)>=ans)continue;
        while(__gcd(k,m)!=1)k++;
        ans=min(ans,k*(g*k+d));
    }
    cout<<ans<<'\n';
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    cin>>c>>t;
    while(t--)solve();
    return 0;
}
