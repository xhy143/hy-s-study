#include<bits/stdc++.h>
using namespace std;
int n;
vector<int> a;
bool check(int v) {
    vector<int> b(n);
    for (int i = 0; i < n; i++) b[i] = (a[i] > v) ? 1 : 0;
    
    if (b[0] == 0 && b[n-1] == 0) return false;
    if (b[0] == 1 && b[n-1] == 1) return true;
    return (n % 2 == 1);
}
int main() {
    freopen("game.in", "r", stdin);
    freopen("game.out", "w", stdout);
    cin >> n;
    a.resize(n);//
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int lo = 0, hi = vals.size() - 1;
    int ans = vals[0];
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (check(vals[mid])) {
            lo = mid + 1;
        } else {
            ans = vals[mid];
            hi = mid - 1;
        }
    }
    cout << ans << endl;
    return 0;
}