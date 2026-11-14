#include<bits/stdc++.h>
using namespace std;
#define int long long
int a,b,c,x,y,C;
signed main(){
    bool sw=0;
    cin>>a>>b>>C;
    c=__builtin_popcountll(c);
    if(c>a+b){
        cout<<-1<<endl;
        return 0;
    }
    if(a>b){
        swap(a,b);
        sw=1;
    }
    if(c<b-a){
        cout<<-1<<endl;
        return 0;
    }
    for(int i=0;i<=59;i++){
        if(a==0&&b==0)break;
        if(C&(1ll<<i)){
            if(b>a){
                y|=(1LL<<i);
                b--;
            }
            else{
                x|=(1ll<<i);
                a--;
            }
        }
    }
    for(int i=0;i<=59;i++){
        if(a==0&&b==0)break;
        if(!(C&(1ll<<i))){
            x|=(1ll<<i);
            y|=(1ll<<i);
            a--;b--;
        }
    }
    if(a!=0||b!=0){
        cout<<-1<<endl;
        return 0;
    }
    if(sw)swap(x,y);
    cout<<x<<' '<<y<<endl;
}