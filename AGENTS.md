# AGENTS.md

本仓库是竞赛（OI/CP）刷题记录，全部 C++。写任何新代码请遵守下面的**竞赛风格**，与
`2026/study/1.cpp`、`2026/study/2.cpp` 保持一致。

## 模板骨架

```cpp
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int maxn=1e5+10,maxm=5e5+10,mod=1e9+7;
int n,m,t;
vector<int>g[maxn];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)g[i].clear();
    ...
    cout<<ans<<endl;
}

signed main(){
    cin>>t;
    while(t--)solve();
    return 0;
}
```

## 规则

1. 只写 `#include<bits/stdc++.h>`，不逐个列头文件；全局 `using namespace std;`。
2. `#define int long long` 让所有 int 自动变 64 位，主函数必须是 `signed main()`，结尾 `return 0;`。
3. 数据范围放在全局：`const int maxn=505,maxm=5e5+10;`（可用 `1e5+10`、`5e5+10` 这种科学计数写法），模数并排写 `mod=1e9+7` / `998244353`；数组一律按 maxn/maxm 开。
4. 读图用邻接表：无权 `vector<int>g[maxn]`，带权 `vector<pair<int,int>>g[maxm]`，加边 `g[u].push_back(v)` / `g[u].emplace_back(make_pair(v,w))`。
5. IO 用 `cin`/`cout`；换行优先 `'\n'`，`solve()` 末尾可用 `endl`；需要时加 `ios::sync_with_stdio(false),cin.tie(nullptr);`。
6. 下标习惯：标号/计数一律 1 基 `for(int i=1;i<=n;i++)`；遍历 vector 内容用 0 基 `for(int i=0;i<n-1;i++)`。
7. 单语句不加大括号（`if(v==fa)continue;`）；多重循环允许压成一行，如 `for(int k=1;k<=n;k++)for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)mp[i][j]=min(mp[i][j],mp[i][k]+mp[k][j]);`
8. 多个变量同一行声明：`int c,n,m,d,q,mp[maxn][maxn],w[maxm];`；循环变量在 for 里逗号声明：`for(int i=1,k;i<=n;i++)`。
9. 变量名全小写、尽量短（`n,m,k,i,j,u,v,x,y,a,b,t,ans,res,pos,siz`），全局变量不显式初始化、靠读入赋值。
10. 不写注释、不写空行分段，函数之间不空行也可以。
11. 多测：`while(t--)solve();`；每组数据只清与 n 相关的部分（`for(int i=1;i<=n;i++)g[i].clear();`、`num.clear();`），不整份重置。
12. `pair` 成员用 `fi`/`se` 宏；无穷大用 `0x3f3f3f3f` / `0x3f3f3f3f3f3f3f3f` + `min`，二维数组初始化 `memset(mp,0x3f,sizeof mp);`（即 INF，不是 0；手动 `mp[i][i]=0`）。
13. 取模写法：`(ans+=(res*num[i]%mod))%=mod;`，长乘积前加 `1LL*`；排序用 `sort(a+1,a+n+1,greater<int>())`。
14. 允许的非模板变体（见 `2026/11/21/9.cpp` 等）：`typedef long long ll;` + `int main()`，缩进用 Tab，运算符前后留空（`i ++`、`ios :: sync_with_stdio`）。除非题目强制，优先用第 2 条的 `#define int long long` 版。
15. 任何除函数以外大括号内容大于等于三条语句请加入大括号并换行，否则压入1行，除非违反语言规范。

## 组合数学（数论）套路

来自 `2026/study/3.cpp` 的习惯：**能预处理的全部预处理进全局数组，询问 O(1)**。

```cpp
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e6+10,p=1e9+7;
int fac[maxn],invf[maxn];
void exgcd(int a,int b,int &x,int &y){
    if(b==0){x=1,y=0;return;}
    exgcd(b,a%b,x,y);
    int z=x;
    x=y;
    y=z-a/b*y;
}
void init(){
    fac[0]=1;
    for(int i=1;i<=maxn;i++)fac[i]=fac[i-1]*i%p;
    int x,y;
    exgcd(fac[maxn],p,x,y);
    invf[maxn]=(x%p+p)%p;
    for(int i=maxn;i>=1;i--)invf[i-1]=invf[i]*i%p;
}
int c(int n,int m){
    if(n<0||m<0||m>n)return 0;
    return fac[n]*invf[m]%p*invf[n-m]%p;
}
signed main(){
    int t;
    init();
    cin>>t;
    while(t--){
        int n,k;
        cin>>n>>k;
        cout<<c(n,k)<<'\n';
    }
}
```

1. `fac`/`invf` 全局开满，`init()` 里 O(maxn) 一次算好，之后每个询问 O(1)。
2. 逆元三选一：`exgcd`（模数不必是素数，3.cpp 用它）、费马 `qpow(a,p-2)`（p 是素数，最快）、线性递推 `inv[i]=p-p/i*inv[p%i]%p`（要批量逆元且 i<p）。
3. 逆阶乘靠**倒推**，不逐个求逆：`invf[i-1]=invf[i]*i%p`，与 `fac[i]=fac[i-1]*i%p` 对称。
4. `c(n,m)` 封成函数，先判 `n<0||m<0||m>n` 返回 0，再 `fac[n]*invf[m]%p*invf[n-m]%p`；乘法先乘后模，靠 `#define int long long` 兜住。
5. 常见扩展：Catalan `c(2*n,n)*invf[n+1]%p`；p 小、n 大用 Lucas 按 p 进制拆；错排 `d[i]=(i-1)*(d[i-1]+d[i-2])%p`。
6. **maxn 必须按题目给**：两个 `long long` 数组开 2e7 就是 320MB，抄模板前先算内存（1e6 约 16MB 才稳妥）。
7. 逆元别写 `x+p%p`（`p%p` 恒为 0，x 为负时仍错），一律 `(x%p+p)%p`。
8. 3.cpp 里的 `const int p` 单开一行、`endl`、`#define int long long ` 尾随空格是早期写法，仍按上面第 3、5、10 条来。
9. 按照实际题目可以更改成更符合题目要求的算法。