#include<bits/stdc++.h>
using namespace std;
int cnt[26];
signed main(){
    string s;
    int T;
    cin>>T;
    while(T--){
        cin>>s;
        memset(cnt,0,sizeof cnt);
        for(char ch:s)cnt[ch-'a']++;
        int l=0,r=s.size()-1;
        while(l<=r){
            int c1=-1,c2=-1,c3=-1;
            for(int i=0;i<26;i++){
                if(cnt[i]==0)continue;
                if(c1==-1)c1=i;
                else if(c2==-1)c2=i;
                else {c3=i;break;}
            }if(l==r){
                s[l]='a'+c1;
                break;
            }
            if(cnt[c1]>=2){
                s[l]='a'+c1;s[r]='a'+c1;
                cnt[c1]-=2;
            }
            else if(cnt[c2]>=2&&c3==-1){
                s[l]='a'+c2;s[r]='a'+c2;
                cnt[c2]-=2;
            }else{
                for(int i=c2;i<26;i++){
                    for(int j=1;j<=cnt[i];j++){
                        s[l++]='a'+i;
                    }
                }
                s[l++]='a'+c1;
                break;
            }
            l++;r--;
        }
        cout<<s<<endl;
    }
    return 0;
}