#include<bits/stdc++.h>
using namespace std;
signed main(){
    int a[100001],n,ans,l=1;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    sort(a+1,a+1+n);
    for(int i=2;i<=n;i++){
        if(a[i]<=a[l])continue;
        l++;
    }
    cout<<n-l+1;
}