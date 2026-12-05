#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    int T;
    cin>>T;
    while(T--){
        int a,b,ca,cb,fa;
        cin>>a>>b>>ca>>cb>>fa;
        a+=b/cb*ca;
        b=b%cb;
        if(a>=fa){
            cout<<0<<endl;
            continue;
        }
        if(ca>cb){
            cout<<fa-a+cb-b-1<<endl;
        }
        else{
            int na=(fa-a-1)%ca,sm=fa-a-na,nb=ceil(sm*1.0/ca)*cb-b;
            cout<<na+nb<<endl;
        }
    }
    return 0;
}