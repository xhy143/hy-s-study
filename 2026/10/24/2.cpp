#include<bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 10;
vector<int> primes;
int prime[maxn];
bool bad[maxn];      
bool wa[maxn];   
void init() {
    for (int i = 2; i <= maxn; ++i) {
        if (!prime[i]) {
            prime[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > prime[i] || i * p > maxn) break;
            prime[i * p] = p;
        }
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr); 
    init(); 
    int n, m;
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        int a;
        cin >> a;
        while(a > 1){
            int p = prime[a];
            bad[p] = true;
            while(a % p == 0) a /= p;
        }
    }
    for(int i = 2; i <= m; i++){
        if(bad[i]){
            for(int j = i; j <= m; j += i){
                wa[j] = true; 
            }
        }
    }
    vector<int> ans;
    for(int i = 1; i <= m; i++){
        if(!wa[i]) ans.push_back(i);
    }
    cout << ans.size() <<endl;
    for(auto x : ans){
        cout << x <<endl; 
    }
    return 0;
}