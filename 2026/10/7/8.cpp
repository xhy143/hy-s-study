#include<bits/stdc++.h>
#define orz 0
#define inf 0x3f3f3f3f
#define ll long long
#define maxn 500005
using namespace std;
int n;
char c[maxn];
vector<int> g[maxn];   // 邻接表：g[u] 存 u 的所有出边终点
int fa[maxn];
ll lst[maxn], sum[maxn], ans;
int s[maxn], top;
void dfs(int x)
{
	int tmp = 0;
	if(c[x] == ')')
	{
		if(top)
		{
			tmp = s[top];
			lst[x] = lst[fa[tmp]] + 1;
			-- top; 
		}
	}
	else if(c[x] == '(') s[++ top] = x; 
	sum[x] = sum[fa[x]] + lst[x];
	for(int v : g[x])   // 遍历 x 的所有子节点
		dfs(v);
	// 回溯复原操作
	if(tmp != 0) s[++ top] = tmp;
	else if(top) -- top;
}

int main()
{
	scanf("%d", &n);
	scanf("%s", c + 1);
	for(int i = 2; i <= n; i ++)
	{
		int f;
		scanf("%d", &f);
		g[f].push_back(i);   // 建边 f -> i
		fa[i] = f;
	}
	dfs(1);
	for(int i = 1; i <= n; i ++)
		ans ^= sum[i] * (ll)i;
	printf("%lld", ans);
	return orz;
}