#include "guess_example.h"
#include <bits/stdc++.h>
using namespace std;

int n, hidden_x, lim, ask_num;

int Ask(int y) {
    ask_num++;
    if (ask_num > lim) {
        return 0; 
    }
    if (hidden_x > y) return 1;
    if (hidden_x < y) return -1;
    return 0;
}

signed main() {
    // 建议勾选 LemonLime 的“定向到标准输入输出”，这样就不需要 freopen 了
    cin >> n >> lim >> hidden_x;
    
    int ans = solve(n, lim);
    
    // 输出选手的答案和实际询问次数
    cout << ans << " " << ask_num << endl;
    return 0;
}