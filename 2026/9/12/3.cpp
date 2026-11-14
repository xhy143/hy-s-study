#include<bits/stdc++.h>
using namespace std;
int n,d,k;
int gcd(int a,int b){
    if(b==0)return a;
    return gcd(b,a%b);
}
signed main(){
    int T;
    cin>>T;
    while(T--){
        cin>>n>>d>>k;
        k--;
        int g=gcd(n,d);
        int a=n/g,b=d/g;
        cout<<(k/a)+1LL*(k%a)*d%n<<endl;
    }
}