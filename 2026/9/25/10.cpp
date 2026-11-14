#include<bits/stdc++.h>
using namespace std;
int n,glgl[13]={29,31,28,31,30,31,30,31,31,30,31,30,31};
int bc=1,y=4713,m=1,d=1,rl=1;
bool isr_rl(int year){
    if(bc==1&&(y-1)%4==0)return 1;
    if(bc==0&&y%4==0)return 1;
    return 0;
}
bool isr(int year){
    if((y%100!=0&&y%4==0)||y%400==0){
        return 1;
    }
}
signed main(){
    int t;
    cin>>t;
    while(t--){
        bc=1,y=4713,m=1,d=1,rl=1;
        cin>>n;
        if(n<1143874){
            bool flag=1;
            while(n){
                if(n<365||(n<366&&(isr_rl(y)))){
                    bool flag=1;
                    if(isr_rl(y)){
                        glgl[2]=29;
                    }
                    while(n){
                        if(n<glgl[m]){
                            d+=n-1;
                            cout<<d<<' '<<m<<' '<<y<<' '<<(bc==1?"BC\n":"\n");
                            flag=0;
                        }
                        n-=glgl[m];
                        m++;
                    }
                    glgl[2]=28;
                    break;
                }
            }
            if(!flag)continue;
        }
    }
}