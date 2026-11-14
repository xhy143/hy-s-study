#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e6;
int pri[maxn+10],n,ans=0;
vector<int>primes;
void init(){
    for(int i=2;i<=maxn;i++){
        if(pri[i]==0){
            primes.push_back(i);
        }
        for(int p:primes){
            if(p*i>maxn)break;
            pri[p*i]=1;
            if(i%p==0)break;
        }
    }
}
bool check8(int p){
    int res=1;
    for(int i=1;i<=8;i++){
        if(res*p>n)return 0;
        res*=p;
    }
    return 1;
}
signed main(){
    init();
    cin>>n;
    for(int p:primes){
        if(check8(p))ans++;
        int q=sqrt(n/p/p);
        q=min(q,p-1);
        int pos=upper_bound(primes.begin(),primes.end(),q)-primes.begin();
        ans+=pos;
    }
    cout<<ans<<endl;
}