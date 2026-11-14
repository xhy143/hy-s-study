#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long power(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}
int main() {
    long long n, k;
    cin >> n >> k;
    if (k >= n - 1) {
        if (n >= MOD) {
            cout << 0 << endl;  
        } else {
            long long ans = 1;
            for (long long i = 2; i <= n; i++) {
                ans = ans * i % MOD;
            }
            cout << ans << endl;
        }
        return 0;
    }
    long long m = k + 1; 
    long long fact = 1;
    for (long long i = 2; i <= m; i++) {
        fact = fact * i % MOD;
    }
    long long exp = n - m;
    long long pw = power(m, exp);
    long long ans = fact * pw % MOD;
    cout << ans << endl;
    return 0;
}