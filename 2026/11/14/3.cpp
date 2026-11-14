#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
int t,n,tot,root=0;
struct node{
    int ch[26],cnt;
    void init(){
        memset(ch,0,sizeof ch);
        cnt=0;
    }
}tree[maxn];
void init(){
    for(int i=0;i<=tot;i++)tree[i].init();
    tot=0;
}
void ins(string s){
    int u=root;
    for(char ch:s){
        int idx=ch-'a';
        if(tree[u].ch[idx]==0)tree[u].ch[idx]=++tot;
        u=tree[u].ch[idx];
    }
    tree[u].cnt++;
}
bool query(string s){
    int u=root;
    for(int i=s.size()-1;i>=0;i--){
        int idx=s[i]-'a';
        if(tree[u].ch[idx]==0)return 0;
        u=tree[u].ch[idx];
        if(tree[u].cnt>0)return 1;
    }
    return 1;
}
bool checker(string s){
    for(int i=0;i<s.size()-1;i++){
        if(s[i]!=s[s.size()-i-1])return false;
    }
    return 1;
}
signed main(){
    cin>>t;
    while(t--){
        cin>>n;
        init();
        string s;
        bool flag=0;
        for(int i=1;i<=n;i++){
            cin>>s;
            if(flag)continue;
            if(checker(s)){
                flag=1;
                continue;
            }
            flag=query(s);
            ins(s);
        }
        if(flag)cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
    return 0;
}