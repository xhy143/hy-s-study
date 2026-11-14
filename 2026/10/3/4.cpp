#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
struct nb{
	char x;
	int lf,rt;
};
nb f[N];
stack<int> stn;
int n;
bool val[N],vis[N];
void dfs(int x){
	if(x<=1e5) return;
	if(f[x].lf) dfs(f[x].lf);
	if(f[x].rt) dfs(f[x].rt);
	if(f[x].x=='!') val[x]=!val[f[x].lf];
	else if(f[x].x=='&') val[x]=val[f[x].lf]&val[f[x].rt];
	else val[x]=val[f[x].lf]|val[f[x].rt];
}
void dfs2(int x){
	vis[x]=true;
	if(f[x].x=='!'){
		dfs2(f[x].lf);
		return;
	}
	if(f[x].x=='&'&&val[f[x].lf]) dfs2(f[x].rt);
	if(f[x].x=='&'&&val[f[x].rt]) dfs2(f[x].lf);
	if(f[x].x=='|'&&!val[f[x].lf]) dfs2(f[x].rt);
	if(f[x].x=='|'&&!val[f[x].rt]) dfs2(f[x].lf);
}
int main(){
    freopen("expr.in","r",stdin);
    freopen("expr.out","w",stdout);
	char a;
	int pos=1e5;
	while(a=getchar(),a!='\n'){
		if(a==' ') continue;
		if(a=='x'){
			int y;
			scanf("%d",&y);
			stn.push(y);
		}else{
			pos++;
			int ty=stn.top();stn.pop();
			if(a=='!'){
				f[pos]={a,ty,0};
				stn.push(pos);
			}else{
				int tx=stn.top();stn.pop();
				f[pos]={a,tx,ty};
				stn.push(pos);
			}
		}
	}
	scanf("%d",&n);
	for(int i=1;i<=n;i++) scanf("%d",&val[i]);
	dfs(pos);
	dfs2(pos);
	int q,y;
	scanf("%d",&q);
	while(q--){
		scanf("%d",&y);
		if(vis[y]) printf("%d\n",!val[pos]);
		else printf("%d\n",val[pos]);
	}
	return 0;
}
