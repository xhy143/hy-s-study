#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,p;
int inv[3000001];
signed main(){
    ios::sync_with_stdio(0);
    cout.tie(0);
    cin>>n>>p;
    inv[1]=1;
    cout<<1<<endl;
    for(int i=2;i<=n;i++){
        inv[i]=(p-p/i)*inv[p%i]%p;
        cout<<inv[i]<<'\n';
    }
}//