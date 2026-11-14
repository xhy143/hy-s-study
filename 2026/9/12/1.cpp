#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=3010,p=1e9+7;
int n,a[maxn];
int mod_exp(int a,int x){
    if(x==0)return 1;
    int e=mod_exp(a,x/2)%p;
    if(x%2==1)return e*e%p*a%p;
    else return e*e%p;
}
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    int ans=0;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++){
            int d=a[j]-a[i];
            int l1=1,r1=i-1,ans1=0,l2=j+1,r2=n,ans2=n+1;
            while(l1<=r1){
                int mid=(l1+r1)/2;
                if(abs(a[mid]-a[i])>d){
                    ans1=mid;
                    l1=mid+1;
                }else{
                    r1=mid-1;
                }
            }
            while(l2<=r2){
                int mid=(l2+r2)/2;
                if(abs(a[mid]-a[j])>=d){
                    ans2=mid;
                    r2=mid-1;
                }else{
                    l2=mid+1;
                }
            }
            ans=(ans+mod_exp(2,ans1+n-ans2+1))%p;
        }
    
    cout<<ans;
    return 0;
}