#include<bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
    int n, X;
    cin >> n >> X;
    vector<pair<int,int>> group[4];   
    ll sum[4] = {0, 0, 0, 0};         
    
    for (int i = 0; i < n; i++) {
        int v, a, c;
        cin >> v >> a >> c;
        group[v].push_back({a, c});
        sum[v] += a;
    }
    vector<vector<int>> dp(4, vector<int>(X + 1, 0));
    for (int t = 1; t <= 3; t++) {
        for (auto& food : group[t]) {
            int a = food.first, c = food.second;
            for (int j = X; j >= c; j--) {
                dp[t][j] = max(dp[t][j], dp[t][j - c] + a);
            }
        }
    }
    int lo = 0, hi = min({sum[1], sum[2], sum[3]});
    int ans = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        bool ok = false;
        for (int i = 0; i <= X && !ok; i++) {
            if (dp[1][i] < mid) continue;
            for (int j = 0; i + j <= X && !ok; j++) {
                if (dp[2][j] < mid) continue;
                int k = X - i - j;
                if (dp[3][k] >= mid) ok = true;
            }
        }
        
        if (ok) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    cout << ans << endl;
    return 0;
}