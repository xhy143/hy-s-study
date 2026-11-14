#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+10;
int n,m,c1,c2,c0,a[maxn],b[maxn],c[maxn],ans;
signed main(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        int t,x;
        cin>>t>>x;
        if(t==0)a[++c0]=x;
        else if(t==1)b[++c1]=x;
        else c[++c2]=x;
    }
    if(c0)sort(a+1,a+1+c0,greater<int>());
    if(c1)sort(b+1,b+1+c1,greater<int>());
    if(c2)sort(c+1,c+1+c2,greater<int>());
    for(int i=2;i<=c0;i++)a[i]+=a[i-1];
    for(int i=2;i<=c1;i++)b[i]+=b[i-1]; 
    int l=1,r=0;
    ans=a[min(m,c0)];
    for(int i=1;i<=c2;i++){
        if(r>c1)break;
        r+=c[i];
        m--;
        while(l<=r&&l<=c1){
            int p1=min(m,l),p0=min(c0,m-p1);
            ans=max(ans,b[p1]+a[p0]);
            l++;
        }
    }
    cout<<ans<<endl;
    return 0;
}