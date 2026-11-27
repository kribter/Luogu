/*
 * P2853 [USACO06DEC] Cow Picnic S
 * 难度：一般
 *
 * 本质：图的遍历（DFS/BFS） + 连通性统计。
 *
 * 核心操作：
 *   1. 建图（单向边），记录 k 头奶牛的初始位置。
 *   2. 对每头奶牛跑一次 DFS/BFS，每到达一个点 Count[u]++。
 *   3. 每次 DFS 前，必须清空 vis 数组（或者用时间戳打标记）。
 *   4. 最后统计 Count[i] == k 的点的个数。
 *
 * 错误记录：
 *   - 死循环/重复搜索导致 MLE/TLE：图遍历必须加 vis 数组防重！
 *   - 多起点搜索：每换一头奶牛，都要重置 vis 数组。
 */

#include <bits/stdc++.h>
using namespace std;

// 路径储存
vector<int> egde[1005];

// 每个牧场的可达的奶牛数
int Count[1005];

// 奶牛的初始位置
int start[105];

int k, n, m;

// 增加一个标记数组
bool vis[1005];

void dfs(int u)
{
    Count[u]++;
    vis[u] = true; // 标记来过

    for (int v : egde[u])
    {
        if (!vis[v]) // 只有没走过的才继续往下走
        {
            dfs(v);
        }
    }
}

int main()
{
    cin >> k >> n >> m;

    // 记录初始位置
    for (int i = 0; i < k; i++)
    {
        int tmp;
        cin >> tmp;
        start[i] = tmp;
    }

    // 记录边
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        egde[u].push_back(v);
    }

    // 奶牛开始走
    for (int i = 0; i < k; i++)
    {
        memset(vis, 0, sizeof(vis)); // 每头奶牛重新出发，清空足迹
        dfs(start[i]);
    }

    // 所有的奶牛走完后去找所有的奶牛都可以到的地并计数
    int ans = 0;
    for (int i = 1; i <= n; i++)
    {
        if (Count[i] == k)
            ans++;
    }

    cout << ans;

    return 0;
}