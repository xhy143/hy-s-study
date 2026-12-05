#include <bits/stdc++.h>
using namespace std;
long long check(int n) {
    long long mxsh = 0;
    for (int a = 0; a <= n; a++) {
        int c = n - a;
        long long dmg = 0;
        int gjcs = min(a, c + 1);
        dmg += 1LL * gjcs * ( (c + 1) + (c + 1 - (gjcs - 1)) ) / 2;
        dmg += (a - gjcs);
        mxsh = max(mxsh, dmg);
    }
    return mxsh;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int x;
        cin >> x;
        for (int n = 1; ; n++) {
            if (check(n) >= x) {
                cout << n << '\n';
                break;
            }
        }
    }
    return 0;
}