#include<bits/stdc++.h>
#define int long long
using namespace std;
int c[100001],h[100001],k,n;
bool check(int x){
    int ans=0;
    for(int i=1;i<=n;i++){
        ans+=((c[i]/x)*(h[i]/x));
    }
    if(ans>=k){
        return 1;
    }
    return 0;
}
signed main(){
    freopen("chocolate.in","r",stdin);
    freopen("chocolate.out","w",stdout);
    int ans=0;
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        cin>>c[i]>>h[i];
    }
    int l=1,r=100001;
    while(l<=r){
        int mid=(l+r)/2;
        if(check(mid)){
            //cout<<l<<" "<<r<<endl;
            l=mid+1;
            ans=mid;
        }
        else r=mid-1;
    }
    cout<<ans;
}