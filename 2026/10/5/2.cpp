#include<bits/stdc++.h>
using namespace std;
#define int long long 
#define pii pair<int,int>
vector<pii>v;
int n,ans=0;
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        int t,d;
        cin>>t>>d;
        v.push_back({t,t+d});
    }
    sort(v.begin(),v.end());
    int pos=0;
    priority_queue<int,vector<int>,greater<int>>pq;
    for(int i=0;;i++){
        if(pq.empty()){
            if(pos==n)break;
            i=v[pos].first;
        }
        while(pos<n&&v[pos].first==i)pq.push(v[pos++].second);
        while(!pq.empty()&&pq.top()<i)pq.pop();
        if(!pq.empty()){
            ans++;
            pq.pop();
        }
    }
    cout<<ans<<endl;
    return 0;
}