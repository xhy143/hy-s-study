#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=5e5+10;
int n,sum[maxn],lst[maxn],fa[maxn];
vector<int>g[maxn];
stack<int>st;
string s;
void dfs(int u){
    int tmp=0;
    if(s[u]==')'){
        if(!st.empty()){
            tmp=st.top();
            lst[u]=lst[fa[tmp]]+1;
            st.pop();
        }
    }else if(s[u]=='(')st.push(u);
    sum[u]=sum[fa[u]]+lst[u];
    for(auto v:g[u])dfs(v);
    if(tmp!=0)st.push(tmp);
    else if(!st.empty())st.pop();
}
signed main(){
    cin>>n>>s;
    s='%'+s;
    for(int i=2;i<=n;i++){
        cin>>fa[i];
        g[fa[i]].push_back(i);
    }
    dfs(1);
    int ans=0;
    for(int i=1;i<=n;i++){
        ans^=(i*sum[i]);
    }
    cout<<ans<<endl;
}