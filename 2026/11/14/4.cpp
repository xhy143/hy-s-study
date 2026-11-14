#include<bits/stdc++.h>
using namespace std;
int T,cnt[26];
string s,a,t;
signed main(){
    cin>>T;
    while(T--){
        cin>>t;
        memset(cnt,0,sizeof(cnt));
        a="";
        for(int i=t.size()-1;i>=0;i--){
            int idx=t[i]-'a';
            if(cnt[idx]==0)a=t[i]+a;
            cnt[idx]++;
        }
        for(int i=0;i<a.size();){
            int idx=a[i]-'a';
            cnt[idx]/=(++i);
        }
        s="";
        for(int i=0;i<t.size();i++){
            int idx=t[i]-'a';
            cnt[idx]--;
            if(cnt[idx]<0)break;
            s+=t[i];
        }
        string s1=s,s2,x;
        x="";
        for(int i=0;i<a.size();i++){
            s2="";x+=s1;
            for(int j=0;j<s1.size();j++){
                if(s1[j]!=a[i]){
                    s2+=s1[j];
                }
            }
            s1=s2;
        }
        if(t==x)cout<<s<<' '<<a<<endl;
        else cout<<-1<<endl;
    }
    return 0;
}