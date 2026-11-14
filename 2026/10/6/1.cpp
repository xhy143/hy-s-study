#include<bits/stdc++.h>
using namespace std;
string a[(1 << 16) + 10];
void dfs(int n){
    if (n == 1){
        a[0] = "0";
        a[1] = "1";
        return;
    }
    dfs(n - 1);
    for (int i = (1 << n - 1); i < (1 << n); i++)
        a[i] = a[i - (1 << n - 1)];
        
    if (n % 2 == 0){ 
        for (int i = 0; i < (1 << n - 1); i++)
            a[i] = '0' + a[i];
        for (int i = (1 << n - 1); i < (1 << n); i++)
            a[i] = '1' + a[i];
    }
    else { 
        for (int i = 0; i < (1 << n - 1); i++)
            if (i % 2 == 0)
                a[i] = '0' + a[i];
            else
                a[i] = '1' + a[i];
        for (int i = (1 << n - 1); i < (1 << n); i++)
            if (i % 2 == 1)
                a[i] = '0' + a[i];
            else
                a[i] = '1' + a[i];
    }
}

int main() {
    freopen("code.in", "r", stdin);
    freopen("code.out", "w", stdout);
    int n;
    cin >> n;
    dfs(n);
    for (int i = 0; i < (1 << n); i++) {
        cout << a[i] << "\n";
    }
    
    return 0;
}