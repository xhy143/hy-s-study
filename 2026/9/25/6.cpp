#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=1e9+7;
int fpow(int a,int b){
    if(b==0)return 1;
    int now=fpow(a,b/2);
    if(b%2==1)return now*now%mod*a;
    return now*now%mod;
}
signed main(){
    int t;
    cin>>t;
    while(t--){
        int k,a,b;
        cin>>k>>a>>b;
        if(a<=b/k){
            cout<<fpow(2,b-(b/k))%mod;
        }else{
            cout<<fpow(2,b-a+1)%mod;
        }
        cout<<endl;
    }
}