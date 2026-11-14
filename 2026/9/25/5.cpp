#include<bits/stdc++.h>
using namespace std;
#define int __int128
typedef long long ll;
int read(){
    ll a;
    cin>>a;
    int b=a;
    return b;
}
void write(int a){
    string b="";
    if(a==0)b="0";
    while(a){
        b+=(char)((a%10)+'0');
        a/=10;
    }
    reverse(b.begin(),b.end());
    cout<<b<<endl;
}
int gcd(int a,int b){
    if(b==0)return a;
    return gcd(b,a%b);
}
int lcm(int a,int b){
    return (a/gcd(a,b))*b;
}
signed main(){
    int t=read();
    while(t--){
        int n=read(),a=read(),b=read(),c=read();   
        int ans=n/a-n/lcm(a,b)+n/c-n/lcm(a,c)+n/lcm(lcm(a,b),c);
        write(ans);   
    }
    return 0;
}