#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+10;
string str[maxn];
int odd[maxn],occ[maxn],a[maxn],tot=0;
int n,cnt[(1<<26)+5];
int dp[maxn],ans;
signed main(){
    cin>>n;
    ans=0;
    for(int i=1;i<=n;i++){
        cin>>str[i];
        int s1=0,s2=0;
        for(int j=0;j<str[i].size();j++){
            int id=str[i][j]-'a';
            s1^=(1<<id);
            s2|=(1<<id);
        }
        odd[i]=s1,occ[i]=s2;
    }
    for(int i=0;i<=25;i++){
        int sta=((1<<26)-1)^(1<<i);
        tot=0;
        for(int j=1;j<=n;j++)if((occ[j]&sta)==occ[j])a[++tot]=odd[j];
        for(int j=0;j<=tot;j++)dp[j]=0;
        for(int j=1;j<=tot;j++){dp[j]=dp[j-1]+cnt[sta^a[j]];cnt[a[j]]++;}
        for(int j=1;j<=tot;j++)cnt[a[j]]=0;
        ans+=dp[tot];
    }
    cout<<ans<<endl;
}