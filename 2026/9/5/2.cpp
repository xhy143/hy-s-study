#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+10;
string s,t;
int lm[maxn],rm[maxn];
int n,m; 
bool c(int len){
    if(len>=n)return 0;
    int lpos,rpos;
    for(int i=0;i+len-1<n;i++){
        int l=i-1,r=i+len;
        if(l<0)lpos=-1;
        else lpos=lm[l];
        if(r>=n)rpos=m;
        else rpos=rm[r];
        if(lpos>=rpos-1){
            return 1;
        }
    }
    return 0;
}
signed main(){
    cin>>s>>t;
    n=s.size(),m=t.size();
    int lp=-1,rp=m;
    for(int i=0;i<n;i++){
        if(s[i]==t[lp+1]){
            lp++;
        }
        lm[i]=lp;
    }
    for(int i=n-1;i>=0;i--){
        if(s[i]==t[rp-1]){
            rp--;
        }
        rm[i]=rp;
    }
    int l=1,r=n,ans=0;
    while(l<=r){
        int mid=(l+r)/2;
        if(c(mid)){
            ans=mid;
            l=mid+1;
        }else{
            r=mid-1;
        }
    }
    cout<<ans<<endl;
    return 0;
}