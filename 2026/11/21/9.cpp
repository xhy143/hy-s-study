#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 350000, mod = 998244353;

int n = 341799, mask;
ll f[maxn][2], g[maxn][2];

int get(int x){ return (mask>>x) & 1; }
int get1(int x){ return x? 5:21; }

void solve()
{
	f[1][1] = 5, g[1][0] = 21;
	for(int i = 2; i <= n; i ++){
		f[i][0] = (f[i-1][1] + f[i-1][0]) * 21 % mod;
		f[i][1] = f[i-1][0] * 5 % mod;
		g[i][0] = (g[i-1][1] + g[i-1][0]) * 21 % mod;
		g[i][1] = g[i-1][0] * 5 % mod;
	}
	ll ans = 0;
	for(mask = 0; mask < (1<<4); mask ++){
		int a = get(0), b = get(1), c = get(2), d = get(3);
		ll s1 = 1;
		(s1 *= get1(a)) %= mod;
		(s1 *= get1(b)) %= mod;
		(s1 *= get1(c)) %= mod;
		(s1 *= get1(d)) %= mod;
		ll s2;
		if(!a && !b) s2 = (f[n][0]+f[n][1]+g[n][0]+g[n][1]) % mod;
		else if(!a && b) s2 = (f[n][0] + g[n][0]) % mod; 
		else if(a && !b) s2 = (g[n][0] + g[n][1]) % mod;
		else if(a && b)  s2 = g[n][0] % mod; 
		ll s3;
		if(!c && !d) s3 = (f[n][0]+f[n][1]+g[n][0]+g[n][1]) % mod;
		else if(!c && d) s3 = (f[n][0] + g[n][0]) % mod;
		else if(c && !d) s3 = (g[n][0] + g[n][1]) % mod;
		else if(c && d)  s3 = g[n][0] % mod;
		bool pa = (a || c); 
		bool pb = (b || d); 
		ll s4;
		if(!pa && !pb) s4 = (f[n][0]+f[n][1]+g[n][0]+g[n][1]) % mod;
		else if(!pa && pb) s4 = (f[n][0] + g[n][0]) % mod; 
		else if(pa && !pb) s4 = (g[n][0] + g[n][1]) % mod;
		else if(pa && pb)  s4 = g[n][0] % mod; 
		
		(ans += s1 * s2 % mod * s3 % mod * s4 % mod) %= mod;
	}
	cout << ans << '\n';
}

signed main()
{
	ios :: sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	solve();
	return 0;
}
