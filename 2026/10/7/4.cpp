#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=4e5+10;
int cnt[maxn],sum[maxn],a[maxn],b[maxn],ans=0;
int n,m;
void add(int*c,int pos,int val){
    for(pos;pos<=m;pos+=pos&(-pos))c[pos]+=val;
}
int ask(int*c,int pos){
    int res=0;
    for(pos;pos>0;pos-=pos&(-pos))res+=c[pos];
    return res;
}
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        b[i]=a[i];
    }
    sort(b+1,b+1+n);
    m=unique(b+1,b+n+1)-b-1;
    for(int i=1;i<=n;i++)a[i]=lower_bound(b+1,b+m+1,a[i])-b;
    for(int i=1;i<=n;i++){
        int s=ask(sum,a[i]),c=ask(cnt,a[i]);
        ans+=c*b[a[i]]-s;
        add(sum,a[i],b[a[i]]);
        add(cnt,a[i],1);
    }
    cout<<ans<<endl;
    return 0;
}