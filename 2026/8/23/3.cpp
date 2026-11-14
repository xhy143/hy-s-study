#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 1e9 + 7;
int fstp(int a, int b) {
    int res = 1;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
int c_large_n(int n, int m) {
    if (m < 0 || m > n) return 0;
    m = min(m, n - m);  
    if (m == 0) return 1;
    int numerator = 1;
    for (int i = 0; i < m; i++) {
        numerator = numerator * (n - i) % mod;
    }
    int denominator = 1;
    for (int i = 2; i <= m; i++) {
        denominator = denominator * i % mod;
    }
    return numerator * fstp(denominator, mod - 2) % mod;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int m, n;
    cin >> m >> n;
    cout << c_large_n(n - 1, m - 1) << endl;
    return 0;
}