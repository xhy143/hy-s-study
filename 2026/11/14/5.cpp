#include<bits/stdc++.h>
using namespace std;
struct node{
    long long cnt;
    string s;
};
int t;
int count(const string&s,const string&p){
    int res=0;
    for(int i=0;i+p.size()<=s.size();i++)if(s.substr(i,p.size())==p)res++;
    return res;
}
string pref(string s){
    if(s.size()<3)return s;
    return s.substr(0,3);
}
string suff(string s){
    if(s.size()<3)return s;
    return s.substr(s.size()-3,3);
}
node merge(const node&a,const node&b){
    node w;
    w.cnt=a.cnt+b.cnt;
    w.s=a.s+b.s;
    w.cnt+=count(suff(a.s)+pref(b.s),"haha");
    if(w.s.size()>=7){
        w.s=pref(w.s)+'@'+suff(w.s);
    }return w;
}
signed main(){
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        map<string,node>mp;
        long long ans;
        for(int i=1;i<=n;i++){
            string var,op;
            cin>>var>>op;
            if(op=="="){
                string a,plus,b;
                cin>>a>>plus>>b;
                mp[var]=merge(mp[a],mp[b]);
            }else{
                string str;
                cin>>str;
                node w;
                w.cnt=count(str,"haha");
                w.s=str;
                mp[var]=w;
            }
            ans=mp[var].cnt;
        }
        cout<<ans<<endl;
    }
    return 0;
}