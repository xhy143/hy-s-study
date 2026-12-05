#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,k,t,cnt[27];
string s,p;
void solve(){
    cin>>n>>k>>s>>p;
    for(int i=0;i<26;i++)cnt[i]=0;
    int flag=1;
    for(int i=0;i<n;i++){
        if(i>=k||i<n-k){
            cnt[s[i]-'a']++;
            cnt[p[i]-'a']--;
        }
        else if(s[i]!=p[i])flag=0;
    }
    for(int i=0;i<26;i++)if(cnt[i])flag=0;
    cout<<(flag?"YES":"NO")<<'\n';
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    cin>>t;
    while(t--)solve();
    return 0;
}
