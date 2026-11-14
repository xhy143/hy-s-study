#include<bits/stdc++.h>
using namespace std;
#define int unsigned long long
map<int,int>mp;
const int p=29,maxn=2e6+10;
stack<int>st,pos;
set<int>S;
string s;
int n,ans=0,has[maxn];
signed main(){
    cin>>n;
    cin>>s;
    s='%'+s;
    S.insert(0);
    mp[0]++;
    for(int i=1;i<=n;i++){
        if(!st.empty()&&s[i]-'a'==st.top()){
            mp[has[pos.top()-1]]++;
            has[i]=has[pos.top()-1];
            st.pop();
            pos.pop();

        }else{
            st.push(s[i]-'a');
            pos.push(i);
            has[i]=has[i-1]*p-s[i]-'a'+1;
            S.insert(has[i]);
            mp[has[i]]++;
        }
    }
    for(auto v:S)ans+=mp[v]*(mp[v]-1)/2;
    cout<<ans<<endl;
}