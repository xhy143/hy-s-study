#include<bits/stdc++.h>
using namespace std;
map<string,int>m;
signed main(){
    int n;
    cin>>n;
    for(int i=1;i<=n;i++){
        string p;
        cin>>p;
        m[p]+=1;
    }
    cout<<52-m.size();
}