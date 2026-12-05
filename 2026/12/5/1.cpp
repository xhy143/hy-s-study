#include<bits/stdc++.h>
using namespace std;
signed solve(){
    int ans;
    string s;
    cin>>s;
    bool a[26];
    for(int i=1;i<=s.size();i++){
        int n=s[i];
        if(n<'a'){
            n+=('a'-'A');
        }
        if(a[n]==0)ans++;
        a[n]++;
    }
    if(ans==5){
        cout<<"Yes\n";
    }else{
        cout<<"No\n";
    }
}
signed main(int argc,char*argv[]){
    int t;
    cin>>t;
    while(t--)solve();
    return 0;
}