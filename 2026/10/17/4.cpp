#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
    int n,m;
    cin>>n>>m;
    int ys=(n+1)/2; 
    int ms=(m+1)/2;
    int pair_ms = ys - ms + 1; 
    if(ms == pair_ms){
        cout << 0 << endl;
    } else {
        cout << min(ms, pair_ms) << endl;
    }
    return 0;
}