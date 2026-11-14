#include<bits/stdc++.h>
using namespace std;
const int maxn=1e7+5,pyl=1e5+10;
int Hash[maxn+pyl];
void solve(){
    long long n,sum=0,ans=0,mxs=-100000,mxt=-1;
    cin>>n;
    Hash[pyl]=1;
    for(int i=1;i<=n;i++){
        char c;
        cin>>c;
        int a=c-'0'-1;
        sum+=a;
        mxt=max(mxt,sum);
        ans+=Hash[sum+pyl];
        Hash[sum+pyl]+=1;
    }
    cout<<ans<<endl;
    for(int i=0;i<=pyl+mxt;i++){
        Hash[i]=0;
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        solve();
    }
}