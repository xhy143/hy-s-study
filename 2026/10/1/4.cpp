#include<bits/stdc++.h>
using namespace std;
signed main(){
    freopen("number.in","r",stdin);
    freopen("number.out","w",stdout);
    string p;
    cin>>p;
    int ans=0;
    for(int i=0;i<p.size();i++){
        if(p[i]=='1'){
            ans++;
        }
    }
    cout<<ans<<endl;
}