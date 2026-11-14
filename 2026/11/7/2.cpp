#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+10,maxd=20;
struct node{
    int val,id;
    bool operator<(const node&oth)const{
        if(val!=oth.val)return val>oth.val;
        return id<oth.id;
    }
}data[maxn];
struct treenode{
    int son[2],size;
}tree[maxn*30];
struct asknode{
    int k,pos,id;
    bool operator<(const asknode&oth)const{
        if(k!=oth.k)return k<oth.k;
        return pos<oth.pos;
    }
}ask[maxn];
int n,q,tot,a[maxn],output[maxn],root;
int nownode(){
    ++tot;
    tree[tot].son[0]=tree[tot].son[1]=0;
    tree[tot].size=0;
    return tot;
}
void insert(int x){
    if(root==0)root=nownode();
    int u=root;
    tree[u].size++;
    for(int i=maxd-1;i>=0;i--){
        int p=(x>>i)&1;
        if(tree[u].son[p])u=tree[u].son[p];
        else{
            tree[u].son[p]=nownode();
            u=tree[u].son[p];
        }
        tree[u].size++;
    }
}
int query(int pos){
    int u=root,res=0;
    for(int i=maxd-1;i>=0;i--){
        if(tree[tree[u].son[0]].size>=pos){
            u=tree[u].son[0];
        }
        else{
            pos-=tree[tree[u].son[0]].size;
            res|=1<<i;
            u=tree[u].son[1];
        }
    }
    return res;
}
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        data[i].val=a[i];data[i].id=i;
    }
    sort(data+1,data+n+1);
    cin>>q;
    for(int i=1;i<=q;i++){
        cin>>ask[i].k>>ask[i].pos;
        ask[i].id=i;
    }
    int pos=0;
    sort(ask+1,ask+1+q);
    for(int i=1;i<=q;i++){
        while(pos+1<=ask[i].k){
            pos++;
            insert(data[pos].id);
        }
        int ans=query(ask[i].pos);
        output[ask[i].id]=a[ans];
    }
    for(int i=1;i<=q;i++)cout<<output[i]<<endl;
    return 0;
}