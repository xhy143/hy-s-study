#include<bits/stdc++.h>
using namespace std;
string s;
int k;
signed main(){
    freopen("repeat.in", "r", stdin);
    freopen("repeat.out", "w", stdout);
    cin >> k >> s;
    int n = s.size();
    if(n % k != 0){
        cout << -1;
        return 0;
    }
    int L = n / k;   
    int ans = 0;
    for(int j = 0; j < L; j++){
        int cnt[26] = {0};
        for(int i = j; i < n; i += L){
            cnt[s[i] - 'a']++;
        }
        int mx = 0;
        for(int c = 0; c < 26; c++){
            mx = max(mx, cnt[c]);
        }
        ans += k - mx;
    }
    cout << ans;
    return 0;
}