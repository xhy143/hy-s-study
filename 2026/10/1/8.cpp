#include <bits/stdc++.h>
using namespace std;
int n;
int k;
int a[200005];
int t[200005];
int main(){
    freopen("second.in","r",stdin);
    freopen("second.out","w",stdout);
    cin>>n;
    for (int i=1;i<=n;i++){
        cin>>a[i];
    }
    sort(a+1,a+n+1);
    int l=-1;
    for (int i=1;i<=n;i++){
        if (a[i]!=l){
            l=a[i];
            t[++k]=a[i];
        }
    }
    if (k<3){
        cout<<-1;
    }
    else{
        cout<<max(t[k-2],t[k]%t[k-1]);
    }
    return 0;
}
