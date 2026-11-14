#include<bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 10;
using ll = long long;
struct node{
    ll a; 
    int id;
    bool operator < (const node &oth) const{
        return a < oth.a;
    }
}dat[maxn];
int n;
ll A, cf, cm, m, maxans, ans_pos, ans_minn;
ll sum[maxn], used = 0, res[maxn], output[maxn];
bool ok(int rpos, ll left, ll minn){
    if (rpos == 0) return true;
    int p = lower_bound(dat + 1, dat + n + 1, node{minn, 0}) - dat;
    p--; 
    p = min(rpos, p);
    if (minn * p - sum[p] <= left) return true;
    else return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> A >> cf >> cm >> m;
    for (int i = 1; i <= n; i++) {
        cin >> dat[i].a; 
        dat[i].id = i;
    }
    sort(dat + 1, dat + n + 1);
    for (int i = 1; i <= n; i++) {
        sum[i] = sum[i - 1] + dat[i].a;
    }
    int pos = n + 1;
    dat[n + 1].a = A;
    maxans = -1;
    while (pos > 0){
        pos--;
        if (pos == 0) break;
        used += (A - dat[pos].a);
        if (used > m) break;
        ll l = dat[1].a, r = A, ans = dat[1].a;
        while (l <= r){
            ll mid = (l + r) / 2;
            if (ok(pos - 1, m - used, mid)) {
                ans = mid;
                l = mid + 1;
            }
            else r = mid - 1;
        }
        if (cf * (n - pos + 1) + cm * ans > maxans) {
            maxans = cf * (n - pos + 1) + cm * ans;
            ans_pos = pos; 
            ans_minn = ans;
        }
    }
    cout << maxans << '\n';
    for (int i = 1; i <= n; i++)
        if (dat[i].a < ans_minn) dat[i].a = ans_minn;
    for (int i = ans_pos; i <= n; i++) dat[i].a = A;
    for (int i = 1; i <= n; i++) output[dat[i].id] = dat[i].a;
    for (int i = 1; i <= n; i++) {
        cout << output[i] << ' ';
    }
    cout << '\n';
    
    return 0;
}