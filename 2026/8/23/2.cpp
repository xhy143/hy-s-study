#include <iostream>
using namespace std;

int main() {
    int adj[7][7] = {0};
    int u, v;
    for (int i = 0; i < 10; i++) {
        cin >> u >> v;
        adj[u][v] = 1;
    }
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}