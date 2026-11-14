#include<bits/stdc++.h>
using namespace std;
bool vis[200005];
signed main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        memset(vis,false,sizeof(vis));
        stack<int>st;
        string s;
        cin>>s;
        for(int i=0;i<s.size();i++){
            int pos=s[i]-'0';
            if(pos==1){
                st.push(i);
            }else if(pos==2){
                if(st.empty()){
                    vis[i]=1;
                }else{
                    vis[st.top()]=1;
                    st.pop();
                }
            }else{
                    vis[i]=1;
                }
        }
        int ans=0;
        for(int i=0;i<n;i++){
            if(vis[i]==0)ans++;
        }
        cout<<ans<<endl;
        for(int i=0;i<n;i++){
            if(vis[i]==0){
                cout<<i+1<<endl;
            }
        }
    }
}