#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+10;
int t,k,n;
struct node{
    int a,b;
    bool operator<(const node&oth)const{
        if(a==oth.a)return b<oth.b;
        return a<oth.a;
    }
}d[maxn];
int ans;
signed main(){
    cin>>t;
    while(t--){
        priority_queue<int>pq;
        while(!pq.empty())pq.pop();
        cin>>n>>k;
        for(int i=1;i<=n;i++)cin>>d[i].a;
        for(int i=1;i<=n;i++)cin>>d[i].b;
        sort(d+1,d+n+1);
        int sum=ans=0;
        for(int i=1;i<=k;i++){
            pq.push(d[i].b);
            sum+=d[i].b;
        }
        ans=d[k].a*sum;
        for(int i=k+1;i<=n;i++){
            if(d[i].b<pq.top()){
                sum-=pq.top();pq.pop();
                sum+=d[i].b;
                ans=min(ans,sum*d[i].a);
                pq.push(d[i].b);
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}
/*
                   _ooOoo_
                  o8888888o
                  88" . "88
                  (| -_- |)
                  O\  =  /O
               ____/`---'\____
             .'  \\|     |//  `.
            /  \\|||  :  |||//  \
           /  _||||| -:- |||||-  \
           |   | \\\  -  /// |   |
           | \_|  ''\---/''  |   |
           \  .-\__  `-`  ___/-. /
         ___`. .'  /--.--\  `. . __
      ."" '<  `.___\_<|>_/___.'  >'"".
     | | :  `- \`.;`\ _ /`;.`/ - ` : | |
     \  \ `-.   \_ __\ /__ _/   .-` /  /
======`-.____`-.___\_____/___.-`____.-'======
                   `=---='
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
            佛祖保佑       永无BUG
*/