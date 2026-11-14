#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+10;
struct node{
    int l,d;
    bool operator<(const node&oth)const{
        return l<oth.l;
    }
}a[maxn];
int p[maxn],ans=0;
signed main(){
    int n,m,pos=1;
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>p[i];
    for(int i=1;i<=m;i++)cin>>a[i].l;
    for(int i=1;i<=m;i++)cin>>a[i].d;
    sort(p+1,p+1+n);
    sort(a+1,a+1+m);
    priority_queue<int>pq;
    for(int i=1;i<=n;i++){
        while(pos<=m&&a[pos].l<=p[i]){
            pq.push(a[pos++].d);
        }
        if(!pq.empty()){
            ans+=p[i]-pq.top();
            pq.pop();
        }
        else ans+=p[i];
    }
    cout<<ans<<endl;
    return 0;
}