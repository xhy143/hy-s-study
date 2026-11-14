#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e5+10;
int a[maxn],n,q,x,k;
bool check(int d){
    int l=x-d,r=x+d;
    int pl=lower_bound(a+1,a+n+1,l)-a;
    int pr=upper_bound(a+1,a+n+1,r)-a;
    if(pr<pl)return 0;
    return (pr-pl)>=k;
}
signed main(){
    cin>>n>>q;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    sort(a+1,a+n+1);
    while(q--){
        cin>>x>>k;
        int l=0,r=2e8,ans=2e8;
        while(l<=r){
            int mid=(l+r)>>1;
            if(check(mid)){
                ans=mid;
                r=mid-1;
            }else{
                l=mid+1;
            }
        }
        cout<<ans<<endl;
    }
}