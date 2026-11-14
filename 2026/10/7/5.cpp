#include<bits/stdc++.h>
using namespace std;
const int maxn=5e5+10;
int n,p[maxn],c[maxn],a[maxn];
void add(int x,int v){
    for(x;x<=n;x+=x&(-x))c[x]+=v;
}
int ask(int x){
    int res=0;
    for(x;x>0;x-=x&(-x)){
        res+=c[x];
    }
    return res;
}
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>p[i];
        add(i,1);
    }
    for(int i=n;i>=1;i--){
        int l=1,r=n,ans=-1;
        while(l<=r){
            int mid=(l+r)/2;
            if(ask(mid)>=p[i]){
                ans=mid;
                r=mid-1;
            }
            else l=mid+1;
        }
        a[ans]=i;
        add(ans,-1);
    }
    for(int i=1;i<=n;i++){
        cout<<a[i]<<' ';
    }
}