#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
struct node {
    int low[11],high[11],cnt;
    bool operator<(const node&oth)const{
        for(int j=1;j<=10;j++)if(high[j]>oth.low[j])return 0;
        return 1;
    }
    void input(){
        for(int j=1;j<=10;j++){
            cin>>low[j];
            high[j]=low[j];
        }
        cnt=1;
    }
    node operator+(const node&oth){
        node c;
        for(int j=1;j<=10;j++){
            c.low[j]=min(low[j],oth.low[j]);
            c.high[j]=max(high[j],oth.high[j]);
        }
        c.cnt=cnt+oth.cnt;
        return c;
    }
};
set<node>s;
int n;
int main(){
    freopen("comp.in","r",stdin);
    freopen("comp.out","w",stdout);
    cin.tie(0);
    ios::sync_with_stdio(0);
    cin>>n;
    while(n--){
        node nn;
        nn.input();
        auto lb=s.lower_bound(nn);
        auto ub=s.upper_bound(nn);
        while(lb!=ub){
            nn=nn+(*lb);
            lb=s.erase(lb);
        }
        s.insert(nn);
        auto iter=--s.end();
        cout<<iter->cnt<<endl;
    }
}