/*
 * P4017 最大食物链计数
 * 难度：一般
 *
 * 本质：DAG（有向无环图）上的路径计数 DP（拓扑排序）。
 *
 * 核心操作：
 *   1. 建图并统计入度：in[b]++。
 *   2. 将所有入度为 0 的节点（生产者）初始化为 v[i] = 1，并压入队列。
 *   3. 拓扑排序：取出队头，遍历邻居，将路径数累加：v[next] = (v[next] + v[tmp]) % 80112002。
 *   4. 邻居入度减 1，减到 0 时入队。
 *   5. 最后统计所有出度为 0（gragh[i].size() == 0）的节点的路径数之和，取模输出。
 *
 * 错误记录：
 *   - 图的数组开 5005 就行，别开 500005（M 是边数，N 是点数，vector 数组按 N 开）。
 *   - 入队和累加的顺序：先累加 v，再 in--，最后 if(in==0) q.push()，逻辑更清晰。
 */

#include <bits/stdc++.h>
using namespace std;

// 图
vector<int> gragh[5005];

// 入度
int in[5005];

// 值
int v[5005];

int main()
{
    int n, m;
    cin >> n >> m;

    int a, b;
    // 处理输入，计算入度
    for (int i = 0; i < m; i++)
    {
        cin >> a >> b;
        gragh[a].push_back(b);
        in[b]++;
    }

    // 把入度为0的节点入队
    queue<int> q;
    for (int i = 1; i <= n; i++)
    {
        if (in[i] == 0)
        {
            q.push(i);
            v[i] = 1;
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
            int next = gragh[tmp][i];

            in[next]--;
            if (in[next] == 0)
            {
                q.push(next);
            }

            v[next] = (v[next] + v[tmp]) % 80112002;
        }
    }

    long long ans = 0;
    for (int i = 1; i <= n; i++)
    {
        if (gragh[i].size() == 0)
        {
            ans += v[i];
            ans %= 80112002;
        }
    }

    cout << ans;

    return 0;
}