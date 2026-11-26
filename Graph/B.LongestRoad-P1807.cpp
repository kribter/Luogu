/*
 * P1807 最长路
 * 难度：一般
 *
 * 本质：DAG（有向无环图）上的最长路 DP（拓扑排序）。
 *
 * 核心操作：
 *   1. 建带权图：vector<pair<int,int>> gragh[N] 存边和权值，同时统计入度 in[v]++。
 *   2. dp 初始化：全部填为极小值（-1e18），dp[1] = 0。
 *   3. 拓扑排序：所有入度为 0 的点入队（不要只把 1 入队，否则拓扑会断裂）。
 *   4. 转移：只有 if (dp[u] != -1e18) 时才去更新邻居，dp[v] = max(dp[v], dp[u] + w)。
 *   5. 输出：dp[n] 还是极小值则输出 -1，否则输出 dp[n]。
 *
 * 错误记录：
 *   - 队列负责“剥洋葱（减入度）”，dp 数组负责“判断是否可达”。
 *   - 必须加 if (dp[u] != -1e18) 判断，否则 -1e18 + 正数边权 会污染不可达的节点。
 *   - 千万不要用 memset 填 -1e18，必须用 fill 或 for 循环。
 */

#include <bits/stdc++.h>
using namespace std;

// 1. 邻接表存图（带权）
// first 是到达的节点，second 是边权
vector<pair<int, int>> gragh[1505];

// 2. 统计入度（拓扑排序必备）
int in[1505];

// 3. DP 数组（记录从 1 到当前节点的最长路）
long long dp[1505];

int main()
{
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        gragh[u].push_back({v, w});
        in[v]++;
    }

    // 初始化dp数组:除了1都设置成负无穷
    fill(dp + 1, dp + n + 1, -1e18);
    dp[1] = 0;

    // 把入度为0的节点入队
    queue<int> q;
    for (int i = 1; i <= n; i++)
    {
        if (in[i] == 0)
        {
            q.push(i);
        }
    }

    // 处理队列
    while (!q.empty())
    {
        // 弹出
        int tmp = q.front();
        q.pop();

        // 处理
        for (int i = 0, sz = gragh[tmp].size(); i < sz; i++)
        {
            int next = gragh[tmp][i].first;
            int value = gragh[tmp][i].second;

            in[next]--;
            if (in[next] == 0)
            {
                q.push(next);
            }

            // 只有 dp[tmp] 是有效的，才去更新别人
            if (dp[tmp] != -1e18)
            {
                dp[next] = max(dp[next], dp[tmp] + value);
            }
        }
    }

    // 判断是否可达
    if (dp[n] > -1e18 / 2)
        cout << dp[n];

    else
        cout << -1;
    return 0;
}