#include <bits/stdc++.h>
using namespace std;
struct node
{
    int r, c, e;
} a[310];
vector<int> adj[310];
int h, w, n, sx, sy, tx, ty, sid, tid, mp[210][210], dx[] = {0, 1, 0, -1}, dy[] = {1, 0, -1, 0};
string str;
bool vis[210][210], bo[210];
void bfs(int id)
{
    queue<node> q;
    q.push(a[id]);
    memset(vis, 0, sizeof(vis));
    vis[a[id].r][a[id].c] = 1;
    while (!q.empty())
    {
        node cur = q.front();
        q.pop();
        int x = cur.r, y = cur.c, e = cur.e;
        if (mp[x][y] && mp[x][y] != id)
            adj[id].push_back(mp[x][y]);
        if (e == 0)
            continue;
        for (int k = 0; k < 4; k++)
        {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 1 || nx > h || ny < 1 || ny > w)
            {
                continue;
            }
            if (mp[nx][ny] == -1 || vis[nx][ny])
                continue;
            q.push({nx, ny, e - 1});
            vis[nx][ny] = 1;
        }
    }
}
bool dfs(int u)
{
    bo[u] = 1;
    if (u == tid)
        return 1;
    for (auto v : adj[u])
    {
        if (bo[v])
            continue;
        if (dfs(v))
            return 1;
    }
    return 0;
}
signed main()
{
    cin >> h >> w;
    for (int i = 1; i <= h; i++)
    {
        cin >> str;
        for (int j = 1; j <= w; j++)
        {
            if (str[j - 1] == 'S')
            {
                sx = i, sy = j;
            }
            else if (str[j - 1] == 'T')
            {
                tx = i, ty = j;
            }
            else if (str[j - 1] == '#')
            {
                mp[i][j] = -1;
            }
        }
    }
    sid = -1, tid = -1;
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        int r, c, e;
        cin >> r >> c >> e;
        a[i] = {r, c, e};
        if (r == sx && c == sy)
            sid = i;
        if (r == tx && c == ty)
            tid = i;
        mp[r][c] = i;
    }
    if (sid == -1)
    {
        cout << "No" << endl;
        return 0;
    }
    if (tid == -1)
    {
        ++n;
        tid = n;
        mp[tx][ty] = n;
        a[n] = {tx, ty, 0};
    }
    for (int i = 1; i <= n; i++)
    {
        bfs(i);
    }
    bool ans = dfs(sid);
    if (ans)
        cout << "Yes" << endl;
    else
        cout << "No" << endl;
    return 0;
}