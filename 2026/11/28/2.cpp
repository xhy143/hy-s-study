#include<bits/stdc++.h>
using namespace std;
#define int long long
int fpow(int a,int b){
    if(b==0)return 1;
    int p=fpow(a,b/2);
    if(b%2==1)return p*p*a;
    return p*p;
}
signed main(){
    int n;
    cin>>n;
    while(n--){
        int a;
        cin>>a;
        int b=a;
        int ans=0;
        int ppt=0;
        while(a){
            ppt++;
            a/=10;
        }
        a=b;
        while(a){
            ans+=(fpow(a%10,ppt));
            a/=10;
        }
        if(b==ans){
            cout<<"T"<<endl;
        }else cout<<"F"<<endl;
    }
}