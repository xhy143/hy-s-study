#include <bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 3e5 + 100;
int n, k, a[maxn], h[maxn], c[maxn];
struct node
{
    int tag, mn;
} tree[maxn * 4];
void build(int node, int l, int r)
{
    if (l == r)
    {
        tree[node].mn = 1e16;
        return;
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
    tree[node].mn=min(tree[node*2].mn,tree[node*2+1].mn);
}
void seg_add(int node, int val)
{
    tree[node].tag += val;
    tree[node].mn = min(tree[node].mn + val, (int)1e16);
}
void down(int node, int l, int r)
{
    if (l == r)
        return;
    if (tree[node].tag == 0)
    {
        return;
    }
    seg_add(node * 2, tree[node].tag);
    seg_add(node * 2 + 1, tree[node].tag);
    tree[node].tag = 0;
}
void modify(int node, int l, int r, int pos, int val)
{
    if (l == r)
    {
        tree[node].mn = min(tree[node].mn, val);
        return;
    }
    down(node, l, r);
    int mid = (l + r) / 2;
    if (pos <= mid)
        modify(node * 2, l, mid, pos, val);
    else
        modify(node * 2 + 1, mid + 1, r, pos, val);
    tree[node].mn = min(tree[node * 2].mn, tree[node * 2 + 1].mn);
}
int query(int node, int l, int r, int pos)
{
    if (l == r)
        return tree[node].mn;
    down(node, l, r);
    int mid = (l + r) / 2;
    if (pos <= mid)
    {
        return query(node * 2, l, mid, pos);
    }
    else
        return query(node * 2 + 1, mid + 1, r, pos);
}
signed main()
{
    int t;
    cin >> t;
    while (t--)
    {
        cin >> n >> k;
        for (int i = 1; i <= n; i++)
        {
            cin >> a[i];
        }
        for (int i = 1; i <= k; i++)
        {
            cin >> c[i];
        }
        for (int i = 1; i <= k; i++)
        {
            cin >> h[i];
        }
        build(1, 0, k);
        a[0] = 0;
        modify(1, 0, k, 0, 0);
        for (int i = 1; i <= n; i++)
        {
            int sum1 = tree[1].mn + c[a[i]];
            sum1 = min(sum1, query(1, 0, k, a[i]) + h[a[i]]);
            int add;
            if (a[i] == a[i - 1])
                add = h[a[i]];
            else
                add = c[a[i]];
            tree[1].tag += add;
            tree[1].mn = min(tree[1].mn + add, (int)1e16);
            modify(1, 0, k, a[i - 1], sum1);
        }
        cout << tree[1].mn << endl;
    }
    return 0;
}