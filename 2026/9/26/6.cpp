#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<long long> S(n + 1, 0);
    for (int i = 0; i < n; i++) S[i + 1] = S[i] + a[i];
    vector<int> mx(n + 1);
   mx[0] = 0;
    for (int i = 1; i <= n; i++) {
        if (S[i] > S[mx[i - 1]])
            mx[i] = i;
        else
            mx[i] = mx[i - 1];
    }
    
    long long best = LLONG_MIN;
    int bd0 = 0, bd1 = 0, bd2 = 0;
    for (int d1 = 0; d1 <= n; d1++) {
        int d0 = mx[d1]; 
        for (int d2 = d1; d2 <= n; d2++) {
            long long res = 2LL * (S[d0] - S[d1] + S[d2]) - S[n];
            if (res > best) {
                best = res;
                bd0 = d0;
                bd1 = d1;
                bd2 = d2;
            }
        }
    }
    
    cout << bd0 << " " << bd1 << " " << bd2 << endl;
    return 0;
}