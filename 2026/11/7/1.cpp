#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+10;
int n,q,a[maxn],b[maxn],l[maxn],r[maxn],maxx=-INT_MAX,cnt0=0;
set<int>s;
signed main(){
    cin>>n>>q;
    for(int i=1;i<=q;i++){
        l[i]=n+1,r[i]=0;
    }
    maxx=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        maxx=max(maxx,a[i]);
        if(a[i]>0){
            l[a[i]]=min(l[a[i]],i);
            r[a[i]]=max(r[a[i]],i);
        }
        else cnt0++;
    }
    if(maxx<q){
        if(cnt0==0){
            cout<<"NO"<<endl;
            return 0;
        }
        for(int i=1;i<=n;i++){
            if(a[i]==0){
                a[i]=q;
                l[q]=i;
                r[q]=i;
                break;
            }
        }
    }
    bool flag=1;
    for(int i=1;i<=n;i++){
        if(a[i]>0&&i==l[a[i]])s.insert(a[i]);
        if(a[i]>0){
            auto it=s.upper_bound(a[i]);
            if(it!=s.end()){
                flag=0;
                break;
            }
        }
        if(a[i]==0){
            if(s.empty())b[i]=1;
            else b[i]=*--s.end();
        }
        else b[i]=a[i];
        if(a[i]>0&&i==r[a[i]])s.erase(a[i]);
    }
    if(flag){
        cout<<"YES"<<endl;
        for(int i=1;i<=n;i++)cout<<b[i]<<' ';
        return 0;
    }cout<<"NO";
}