#include<bits/stdc++.h>
using namespace std;
int Alice(string s){
    int x=0;
    int n=s.size();
    s='%'+s;
    for(int i=1;i<=n;i++)if(s[i]=='1')x^=i;
    return x;
}
int Bob(string t,int x){
    int n=t.size();
    t='%'+t;
    for(int i=1;i<=n;i++)if(t[i]=='1')x^=i;
    return x;
}