#include<bits/stdc++.h>
using namespace std;
signed main(){
    int n,m;
    cin>>n>>m;
    int a[101];
    memset(a,0,sizeof(a));
    int pos=0;
    for(int i=1;i<=m;i++){
        a[pos+1]++;
        (pos+=1)%=n;
    }
    for(int i=1;i<=n;i++)cout<<a[i]<<endl;
}