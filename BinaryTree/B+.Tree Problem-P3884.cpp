/*
 * P3884 [JLOI2009] 二叉树问题
 * 难度： 难
 * 关键点：DFS 统计、LCA（最近公共祖先）求距离
 * 核心思路：
 *   1. 深度和宽度：一次 DFS 搞定。传参当前层数 d，用 cnt[d] 统计每层节点数。
 *      最大深度就是 DFS 走到的最大 d，宽度就是 cnt 数组的最大值。
 *   2. 距离：利用 depth[] 和 father[] 求 LCA。
 *      先将较深的节点往上跳，直到和较浅节点深度相同；
 *      然后两个节点一起往上跳，直到相遇（即为 LCA）。
 *      最终距离公式：(depth[u] - depth[lca]) * 2 + (depth[v] - depth[lca])。
 * 坑点：
 *   1. 题目给了 n-1 条边，最后一行才是查询的 x,y，输入循环只能跑 n-1 次；
 *   2. 求 LCA 往上跳时，变量千万别写串（比如 tu 和 tv）；
 *   3. 深度更新直接放在 DFS 开头，不要只放在叶子节点，防止特判漏掉。
 */

#include <bits/stdc++.h>
using namespace std;

int n;

// 深度
int dep = 0;
int depth[105];

// 每层宽度
int cnt[105] = {0};

struct node
{
    int father;
    int l = 0, r = 0;
} Tree[105];

void DFS(int d, int u)
{
    // 该层节点数量+1
    cnt[d]++;

    // 该节点深度
    depth[u] = d;

    // 走到任何一个节点，都尝试更新最大深度（更安全）
    dep = max(d, dep);

    // 遍历左右孩子
    if (Tree[u].l)
        DFS(d + 1, Tree[u].l);
    if (Tree[u].r)
        DFS(d + 1, Tree[u].r);
}

int getDist(int u, int v)
{
    int tu = u, tv = v;

    // 调整到深度相同
    while (depth[tu] > depth[tv])
    {
        tu = Tree[tu].father;
    }
    while (depth[tu] < depth[tv])
    {
        tv = Tree[tv].father;
    }

    while (tv != tu)
    {
        tv = Tree[tv].father;
        tu = Tree[tu].father;
    }

    return (depth[u] - depth[tu]) * 2 + (depth[v] - depth[tv]);
}

int main()
{
    cin >> n;

    for (int i = 0; i < n - 1; i++)
    {
        int u, v;
        cin >> u >> v;

        // 先放左边
        if (!Tree[u].l)
            Tree[u].l = v;
        else
            Tree[u].r = v;

        // 父节点
        Tree[v].father = u;
    }

    int u, v;
    cin >> u >> v;

    DFS(1, 1);
    int col = 0;
    for (int i = 1; i <= dep; i++)
        col = max(col, cnt[i]);

    cout << dep << '\n'
         << col << '\n'
         << getDist(u, v) << '\n';

    return 0;
}