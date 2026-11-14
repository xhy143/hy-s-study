#include<bits/stdc++.h>
using namespace std;
int n, ans, num[100005];
struct node{ int x, t; } h;
queue<node> q;
int main(){
    freopen("port.in","r",stdin);
    freopen("port.out","w",stdout);
	cin >> n;
	for(int i=1, t, k; i<=n; i++){
		cin >> t >> k;
		for(int j=1, x; j<=k; j++)
			cin >> x,
			q.push({x, t}),
			ans+=(++num[x]==1);
		for (h=q.front(); q.size()!=0&&h.t+86400<=t; q.pop(), h=q.front())
			ans-=(--num[h.x]==0);
		cout << ans << '\n';
	}
	return 0;
}