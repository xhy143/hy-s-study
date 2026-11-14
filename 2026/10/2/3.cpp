#include<bits/stdc++.h>
#define pb push_back
using namespace std;
const int maxn=3010;
const int inf=10000000;
int n,m;
int ans=inf;
int s1,s2,t1,t2;
vector<int>v[maxn],w[maxn];
bool k[maxn],Vis[maxn];
queue<int>q;
void DFS(int x,int len,int Len)
{
	if(x==s2)
	{
		ans=min(ans,len);
		return ;
	}
	if(Len==t2||len>=ans) return ;
	for(int i=0;i<v[x].size();i++)
		if(!Vis[w[x][i]])
		{
			Vis[w[x][i]]=1;
			DFS(v[x][i],len+!k[w[x][i]],Len+1);
			Vis[w[x][i]]=0;
		}
}
void dfs(int x,int len)
{
	if(x==s1)
	{
		DFS(1,len,0);
		return ;
	}
	if(len==t1) return ;
	for(register int i=0;i<v[x].size();i++)
		if(!k[w[x][i]])
				k[w[x][i]]=1,dfs(v[x][i],len+1),k[w[x][i]]=0;
}
int main(){
    freopen("road.in","r",stdin);
    freopen("road.out","w",stdout);
	cin>>n>>m;
	int x,y;
	for(int i=1;i<=m;i++)
		cin>>x>>y,v[x].pb(y),v[y].pb(x),w[x].pb(i),w[y].pb(i);
	cin>>s1>>t1>>s2>>t2;
	dfs(1,0);
	if(ans==inf)
		cout<<-1<<endl;
	else
		cout<<m-ans<<endl;
	return 0;
} 
