/*
 * P3916 图的遍历
 * 难度：一般
 * 本质：反向建图 + 记忆化搜索（或 BFS 染色）。
 *
 * 核心操作：
 *   1. 读入 a->b 时，反向建图 p[b].push_back(a)。
 *   2. 从 n 到 1 倒序遍历 i。
 *   3. 如果 ans[i] == 0，说明它还没被更大的数访问过，于是调用 dfs(i, i)，把 i 能反向到达的所有点的 ans 都标为 i。
 *
 * 错误记录：
 *   - 仅仅遍历一层的邻居是不够的，必须用 DFS/BFS 沿着反向边一直传染到底。
 *   - 必须从大到小遍历，保证先填进 ans 的是最优解。
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> p[100005];
int n, m;
int ans[100005];

// 核心：从 u 出发，把所有能反向到达 u 的节点，答案都染成 val
void dfs(int u, int val)
{
    ans[u] = val; // 染色
    for (unsigned i = 0; i < p[u].size(); i++)
    {
        int v = p[u][i];
        if (ans[v] == 0) // 如果没染过色
        {
            dfs(v, val); // 继续往下染色
        }
    }
}

int main()
{
    cin >> n >> m;

    int a, b;
    while (m--)
    {
        cin >> a >> b;
        // 反向建表
        p[b].push_back(a);
    }

    // 从大到小遍历，保证每次染色的都是当前能到达的最大编号
    for (int i = n; i > 0; i--)
    {
        if (ans[i] == 0)
        {
            dfs(i, i); // 没被染过色，就以自己为最大值往下染
        }
    }

    // 输出
    for (int i = 1; i <= n; i++)
    {
        cout << ans[i] << ' ';
    }
    return 0;
}