#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+10;
int n,a[maxn],b[maxn],mark[maxn],sumb[maxn],cnt[maxn],ans[maxn];
int binary_search(int x){
    int l=1,r=n,ans=n+1;
    while(l<=r){
        int mid=(l+r)/2;
        if(sumb[mid]>=x){
            ans=mid;
            r=mid-1;
        }else{
            l=mid+1;
        }
    }
    return ans;
}

signed main(){
    int t;
    cin>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=n;i++){
            cin>>b[i];
            mark[i] = 0;
            ans[i] = 0;
            sumb[i]=sumb[i-1]+b[i];
        }
        for(int i=1;i<=n;i++){
            int pos=binary_search(a[i]+sumb[i-1]);
            if(pos-1>=i){
                mark[i]++;
                mark[pos]--;
            }
            if(pos<=n)ans[pos]+=a[i]-(sumb[pos-1]-sumb[i-1]);
        }
        int cnt=0;
        for(int i=1;i<=n;i++){
            cnt+=mark[i];
            ans[i]+=b[i]*cnt;
            cout<<ans[i]<<' ';
        }
        cout<<endl;
    }
}