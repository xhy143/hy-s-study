#include<bits/stdc++.h>
using namespace std;
int n,v,w[101],ans=0;
signed main(){
    cin>>n>>v;
    for(int i=1;i<=n;i++){
        cin>>w[i];
    }
    for(int i=1;i<n-1;i++){
        for(int j=i+1;j<n;j++){
            for(int k=j+1;k<=n;k++){
                int we=i+j+k;
                if(we>v)break;
                ans=max(ans,w[i]+w[j]+w[k]);
            }
        }
    }
    cout<<ans<<endl;
}