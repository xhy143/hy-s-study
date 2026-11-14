#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e6;
int pri[maxn+10],n,ans=0,cnt[maxn+10],q,minp[maxn+10];
vector<int>primes,a;
void init(){
    for(int i=2;i<=maxn;i++){
        if(pri[i]==0){
            primes.push_back(i);
            cnt[i]=1;
        }
        for(int p:primes){
            if(p*i>maxn)break;
            pri[p*i]=1;
            if(i%p==0){
                cnt[p*i]=cnt[i];
            }else cnt[p*i]=cnt[i]+1;
        }
    }
    for(int i=1;i<=maxn;i++){
        if(cnt[i]==2)a.push_back(i);
    }
}
signed main(){
    init();
    cin>>q;
    while(q--){
        cin>>n;
        n=sqrt(n);
        int pos=upper_bound(a.begin(),a.end(),n)-a.begin();
        cout<<a[pos-1]*a[pos-1]<<endl;
    }
    return 0;
}