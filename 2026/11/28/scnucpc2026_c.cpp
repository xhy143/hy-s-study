#include<bits/stdc++.h>
using namespace std;
#define int long long
int lab[65][65];
void init(){
    for(int i=1;i<=64;i++)for(int j=1;j<=64;j++){
        lab[i][j]=0;
        if(j==64)lab[i][j]^=i-1;
        if(i==64)lab[i][j]^=(j-1)<<6;
    }
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    init();
    string who,bd[65];
    cin>>who;
    for(int i=1;i<=64;i++)cin>>bd[i];
    int s=0;
    for(int i=1;i<=64;i++)for(int j=1;j<=64;j++)if(bd[i][j-1]=='1')s^=lab[i][j];
    int x,y;
    if(who=="Alice"){
        int a,b;cin>>a>>b;
        int code=((b-1)<<6)|(a-1);
        int target=s^code;
        x=(target&63)+1;
        y=(target>>6)+1;
    }
    else{
        x=(s&63)+1;
        y=(s>>6)+1;
    }
    cout<<x<<' '<<y<<'\n';
    return 0;
}
