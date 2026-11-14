#include<bits/stdc++.h>
using namespace std;
const int MAXN = 105;
const int MAXX = 10005;
const int INF = 1e9;
int dp[MAXN][MAXN][MAXX];
int main() {
    int n, X, Y;
    cin >> n >> X >> Y;
    
    vector<int> A(n + 1), B(n + 1);
    for (int i = 1; i <= n; i++) cin >> A[i] >> B[i];
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++)
            for (int k = 0; k <= X; k++)
                dp[i][j][k] = INF;
    dp[0][0][0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= i; j++) {
            for (int k = 0; k <= X; k++) {
                dp[i][j][k] = dp[i-1][j][k];
                if (j >= 1 && k >= A[i] && dp[i-1][j-1][k - A[i]] != INF) {
                    dp[i][j][k] = min(dp[i][j][k], dp[i-1][j-1][k - A[i]] + B[i]);
                }
            }
        }
    }
    int q = 0;
    for (int j = 0; j <= n; j++) {
        for (int k = 0; k <= X; k++) {
            if (dp[n][j][k] <= Y) {
                q = max(q, j);
            }
        }
    }
    cout << min(q + 1, n) << endl;
    return 0;
}