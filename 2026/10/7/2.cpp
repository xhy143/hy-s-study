#include<bits/stdc++.h>
using namespace std;
const int maxn=6e7;
vector<int>prime;
vector<long long>pri_s;
bool b[maxn+10];
long long x;
signed main(){
    freopen("sum.in","r",stdin);
    freopen("sum.out","w",stdout);
    for(int i=2;i<=maxn;i++){
        if(!b[i]){
            prime.push_back(i);
        }
        for(int j:prime){
            if(1ll*i*j>maxn){
                break;
            }
            b[i*j]=1;
            if(i%j==0)break;
        }
    }
    long long sum=0;
    for(int j:prime){
        sum+=j;
        pri_s.push_back(sum);
    }
    int t;
    cin>>t;
    while(t--){
        cin>>x;
        if(x==0){cout<<1<<endl;continue;}
        int p=lower_bound(pri_s.begin(),pri_s.end(),x)-pri_s.begin();
        if(pri_s[p]!=x){
            cout<<0<<endl;
            continue;
        }
        cout<<prime[p+1]-prime[p]<<endl;
    }
    return 0;
}