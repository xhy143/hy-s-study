#include<bits/stdc++.h>
using namespace std;
int a[200001],b[200001];
signed main(){
    int n,k;
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        b[i]=a[i];
    }
    sort(a+1,a+1+n);
    bool f=0;
    for(int i=1;i<=n;i++){
        if(a[i]!=b[i]){
            if(f==1){
                cout<<"No"<<endl;
                return 0;
            }
            i=i+k-1;
            f=1;
        }
    }
    cout<<"Yes";
}