#include<bits/stdc++.h>
using namespace std;
int month[13]={29,31,28,31,30,31,30,31,31,30,31,30,31};
signed main(){
    int d1,d2;
    freopen("date.in","r",stdin);
    freopen("date.out","w",stdout);
    cin>>d1>>d2;
    int y1=d1/10000, y2=d2/10000;
    int ans=0;
    for(int i=y1;i<=y2;i++){
        int md = 0;
        int k = i;
        for(int j=0;j<4;j++){
            md = md*10 + k%10;
            k /= 10;
        }
        int mon = md/100, day = md%100;
        if(mon < 1 || mon > 12) continue;
        int idx;
        if(mon == 2){
            if(i%100==0) idx = (i%400==0) ? 0 : 2;
            else idx = (i%4==0) ? 0 : 2;
        } else {
            idx = mon;
        }
        if(day < 1 || day > month[idx]) continue;
        int m = i*10000 + md;
        if(m >= d1 && m <= d2) ans++;
    }
    cout<<ans;
    return 0;
}