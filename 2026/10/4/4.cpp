#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 15;

int main() {
    int n, T, m;
    cin >> n >> T >> m;
    
    int full = (1 << n) - 1;
    vector<vector<bool>> conflict(n, vector<bool>(n, false));
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        conflict[a][b] = conflict[b][a] = true;
    }
    vector<bool> con(1 << n, false);
    for (int s = 0; s < (1 << n); s++) {
        bool has_conflict = false;
        for (int i = 0; i < n && !has_conflict; i++) {
            if (!(s & (1 << i))) continue;
            for (int j = i + 1; j < n; j++) {
                if (!(s & (1 << j))) continue;
                if (conflict[i][j]) {
                    has_conflict = true;
                    break;
                }
            }
        }
        con[s] = has_conflict;
    }
    vector<vector<ll>> dp(T + 1, vector<ll>(1 << n, 0));
    dp[0][0] = 1;
    
    for (int i = 1; i <= T; i++) {
        for (int s = 1; s < (1 << n); s++) {
            for (int t = s; t > 0; t = (t - 1) & s) {
                if (con[t]) continue;   
                dp[i][s] += dp[i-1][s ^ t];
            }
        }
    }
    ll fact = 1;
    for (int i = 1; i <= T; i++) fact *= i;
    
    cout << dp[T][full] / fact << endl;
    return 0;
}