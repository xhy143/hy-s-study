#include<bits/stdc++.h>
using namespace std;
int a[1001],n,q;
signed main(){
    freopen("librarian.in","r",stdin);
    freopen("librarian.out","w",stdout);
    cin>>n>>q;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    sort(a+1,a+1+n);
    while(q--){
        int p,x;
        cin>>p>>x;
        int pp=pow(10,p);
        int f=0;
        for(int i=1;i<=n;i++){
            if(a[i]%pp==x){
                cout<<a[i]<<endl;
                f=1;
                break;
            }
        }
        if(f==0)cout<<-1<<endl;
    }
}