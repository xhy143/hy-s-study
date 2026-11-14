#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<pair<int,char>>v;
#define fi first 
#define se second 
int ans=0;
signed main(){
    int n;
    cin>>n;
    v.push_back({0,0});
    for(int i=1;i<=n;i++){
        int a;
        char b;
        cin>>a>>b;
        v.push_back({a,b});
    }
    int l=1,r=n;
    while(l<=r){
        int d=min(v[l].fi,v[r].fi);
        if(v[l].se!=v[r].se)ans+=d;
        v[l].fi-=d;
        v[r].fi-=d;
        if(v[l].fi<=0)l++;
        if(v[r].fi<=0)r--;
    }
    cout<<ans<<endl;
    return 0;
}