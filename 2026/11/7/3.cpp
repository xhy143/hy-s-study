#include<bits/stdc++.h>
#define int long long
#define lc ((t)<<1)
#define rc ((t)<<1|1)
using namespace std;
const int maxn=5e5+10;
struct node{
    int l,r,sum,maxsum;
}tree[4*maxn];
int B,a[maxn],n,q,qx,qv;
void update(int t){
    tree[t].sum=tree[lc].sum+tree[rc].sum;
    tree[t].maxsum=max(tree[lc].maxsum,tree[lc].sum+tree[rc].maxsum);
}
void build(int t,int l,int r){
    tree[t].l=l;tree[t].r=r;
    if(l==r){
        tree[t].sum=a[l]-B;
        tree[t].maxsum=a[l]-B;
        return;
    }
    int mid=(l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
    update(t);
}
void add(int t){
    if(tree[t].l==tree[t].r){
        tree[t].sum=qv;
        tree[t].maxsum=qv;
        return;
    }
    int mid=(tree[t].l+tree[t].r)/2;
    if(qx<=mid)add(lc);
    else add(rc);
    update(t);
}
int ask(int t){
    if(tree[t].l==tree[t].r){
        qv+=tree[t].sum;
        return tree[t].l;
    }
    if(qv+tree[lc].maxsum>=0)return ask(lc);
    else{
        qv+=tree[lc].sum;
        return ask(rc);
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n>>B>>q;
    for(int i=1;i<=n;i++)cin>>a[i];
    build(1,1,n);
    for(int i=1;i<=q;i++){
        int val;
        cin>>qx>>val;
        qv=val-B;
        a[qx]=val;
        add(1);
        qv=0;
        int pos=ask(1);
        cout<<fixed<<setprecision(12)<<(double)(qv+B*pos)/pos<<endl;
    }
    return 0;
}