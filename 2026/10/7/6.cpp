#include<bits/stdc++.h>
using namespace std;
const int maxn = 2e5 + 10;
struct node{
    int r, id;
};
vector<node> ask[maxn];
int n, q, h[maxn], ans[maxn], stk[maxn], top = 0;
int main(){
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> h[i];
    for (int i = 1; i <= q; i++){
        int l, r;
        cin >> l >> r;
        ask[l].push_back({r, i});
    }
    for (int i = n; i >= 1; i--){
        for (node &e: ask[i]){
            int j = e.r, id = e.id;
            int l = 1, r = top, res = 0;
            while (l <= r){
                int mid = (l + r) >> 1;
                if (stk[mid] > j){
                    res = mid;
                    l = mid + 1;
                }
                else r = mid - 1;
            }
            ans[id] = res;
        }
        while (top > 0 && h[i] > h[stk[top]]) top--;
        stk[++top] = i;
    }
    for (int i = 1; i <= q; i++)
        cout << ans[i] << '\n';
    return 0;
}