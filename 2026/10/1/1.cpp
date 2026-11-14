#include<bits/stdc++.h>
using namespace std;
int a[101],n,ans=0,vis[101];
bool find(int x){
    int l=1,r=n;
    while(l<=r){
        int mid=(l+r)/2;
        if(a[mid]==x)return 1;
        if(a[mid]>x){
            r=mid-1;
        }else{
            l=mid+1;
        }
    }
    return 0;
}
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        vis[i]++;
    }
    sort(a+1,a+n+1);
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            for(int k=j+1;k<=n;k++){
                if(a[i]+a[j]==a[k]&&vis[k]!=0){
                    ans++;
                    vis[k]--;
                }
            }
        }
    }
    cout<<ans<<endl;
}