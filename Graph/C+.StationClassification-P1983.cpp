/*
 * P1983 [NOIP 2013 普及组] 车站分级
 * 难度：难
 *
 * 本质：图论建模 + 求 DAG（有向无环图）的最长路（层数）。
 * 核心逻辑：始发站到终点站之间，【未停靠站】级别 < 【停靠站】级别。连边：未停靠站 -> 停靠站。
 *
 * ================== 方案一：你的 AC 版（扫描法） ==================
 * 核心操作：
 *   1. 建图：用邻接矩阵 graph[i][j] 存边，天然去重。
 *   2. 找起点：每轮全图扫描，如果某个点没被访问过 (vis[i]==false) 且没有任何点指向它，就入队。
 *   3. 删边：弹出队头时，把它指向其他点的边全部设为 false。
 *   4. 分层：外层 while 弹空当前队列，ans++；内层再次全图扫描找下一层入度为0的点入队。
 * 错误记录（卡死原因）：
 *   - 再入队时忘了判断 !vis[i]，导致已经访问过的点被反复塞回队列，死循环。
 * 优缺点：
 *   - 优点：直观，不需要额外的入度数组，直接“物理删边”。
 *   - 缺点：每次都要扫描全图 O(N^2)，总复杂度近 O(N^3)，本题 N<=1000 刚好卡过，数据一旦加强必 TLE。
 *
 * ================== 方案二：优化版（入度维护法） ==================
 * 核心操作：
 *   1. 建图：用邻接矩阵 graph[i][j] 存边，并且维护 in_degree[v] 入度数组。
 *   2. 标记停靠站：用 bool stopped[1005] 快速判断站点是否停靠，处理完后要记得清空重置。
 *   3. 初始入队：把入度 in_degree[i] == 0 的点入队。
 *   4. 拓扑分层（求最长路）：外层 while 记录层数 ans++，内层用 int size = q.size() 锁死当前层。
 *      弹出 u 时，遍历 u 的邻居 v，in_degree[v]--；如果减到 0，入队作为下一层。
 * 优缺点：
 *   - 优点：标准拓扑排序，实时维护入度，O(N^2) 极速，不怕数据加强。
 *   - 缺点：代码稍长，需要理清“层”的概念。
 *
 * ================== 共同避坑记录 ==================
 *   1. 【状态重置】标记停靠站的 bool 数组，每趟车处理完后必须立刻清空（memset 或用完还原），否则影响下一趟。
 *   2. 【去重】建图时如果不去重，同一对点出现多条边会导致入度虚高，节点永远减不到 0。
 *   3. 【层数计算】ans 的更新时机必须是在“当前层全部处理完之后”。不能刚出队就 ans++，否则一层会被重复计算多次。
 */
#include <bits/stdc++.h>
using namespace std;

bool graph[1005][1005];
bool vis[1005];
int n, m;

int main()
{
    cin >> n >> m;

    // 数据处理
    while (m--)
    {
        int q[1005], s;
        cin >> s;
        // 先读入
        for (int i = 0; i < s; i++)
        {
            cin >> q[i];
        }
        // 再更新
        for (int i = q[0] + 1, id = 1; i < q[s - 1]; i++)
        {
            if (i == q[id])
            {
                id++;
            }
            else
            {
                for (int j = 0; j < s; j++)
                {
                    graph[i][q[j]] = true;
                }
            }
        }
    }

    // 队列处理
    queue<int> q;
    // 先把目前入度为0的放入队列中
    for (int i = 1; i <= n; i++)
    {
        bool flag = true;
        for (int j = 1; j <= n && !vis[i]; j++)
        {
            if (graph[j][i])
            {
                flag = false;
                break;
            }
        }

        if (flag)
        {
            vis[i] = true;
            q.push(i);
        }
    }

    int ans = 0;
    while (!q.empty())
    {
        // 先出队一次
        while (!q.empty())
        {
            int id = q.front();
            q.pop();

            for (int i = 1; i <= n; i++)
            {
                graph[id][i] = false;
            }
        }

        // 每次计数加1
        ans++;

        // 再入队
        for (int i = 1; i <= n; i++)
        {
            // 加上 !vis[i]，如果点已经访问过，直接跳过
            if (!vis[i])
            {
                bool flag = true;
                for (int j = 1; j <= n; j++)
                {
                    if (graph[j][i])
                    {
                        flag = false;
                        break;
                    }
                }

                if (flag)
                {
                    vis[i] = true;
                    q.push(i);
                }
            }
        }
    }

    cout << ans;

    return 0;
}

/*
#include <bits/stdc++.h>
using namespace std;

// 邻接矩阵存图
bool graph[1005][1005];
// 记录每个点的入度
int in_degree[1005];
// 标记当前车次停靠的站点
bool stopped[1005];

int n, m;

int main()
{
    cin >> n >> m;

    // 1. 建图
    while (m--)
    {
        int s;
        cin >> s;
        vector<int> stops(s);

        // 读入并标记停靠站
        for (int i = 0; i < s; i++)
        {
            cin >> stops[i];
            stopped[stops[i]] = true;
        }

        // 遍历始发站到终点站之间的所有站
        for (int i = stops[0] + 1; i < stops[s - 1]; i++)
        {
            // 如果该站没有停靠，说明它的级别严格低于所有停靠站
            if (!stopped[i])
            {
                for (int j = 0; j < s; j++)
                {
                    int v = stops[j];
                    // 去重：如果这条边之前没建过，才建边并增加入度
                    if (!graph[i][v])
                    {
                        graph[i][v] = true;
                        in_degree[v]++;
                    }
                }
            }
        }

        // 恢复现场，给下一趟车使用
        for (int i = 0; i < s; i++)
        {
            stopped[stops[i]] = false;
        }
    }

    // 2. 分层拓扑排序（求最长路）
    queue<int> q;

    // 把所有入度为 0 的点入队
    for (int i = 1; i <= n; i++)
    {
        if (in_degree[i] == 0)
        {
            q.push(i);
        }
    }

    int ans = 0;

    // 开始 BFS
    while (!q.empty())
    {
        ans++;                  // 进入新的一层，级别数 +1
        int size = q.size();    // 记录当前层有多少个点

        // 把当前这一层的点全部处理完
        while (size--)
        {
            int u = q.front();
            q.pop();

            // 遍历 u 能到达的所有点
            for (int v = 1; v <= n; v++)
            {
                if (graph[u][v])
                {
                    in_degree[v]--; // 入度减 1

                    // 如果入度减到 0，说明前置条件都满足了，入队作为下一层
                    if (in_degree[v] == 0)
                    {
                        q.push(v);
                    }
                }
            }
        }
    }

    cout << ans << '\n';
    return 0;
}*/