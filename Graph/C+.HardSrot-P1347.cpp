/*
 * P1347 [ECNA 2001] 排序
 * 难度：难
 *
 * 本质：增量式拓扑排序（或传递闭包），判断有向图是否有环、是否形成全序。
 *
 * 【方案一：拓扑排序（正解）】
 *   1. 边读入边建图：A < B 意味着 A -> B，in[B]++。
 *   2. 每加一条边，备份一份 in 数组，跑一次拓扑排序。
 *   3. 【判环】如果出队节点数 < n，说明有环，输出矛盾。
 *   4. 【判唯一】在跑拓扑的过程中，如果队列大小曾经 > 1，说明有多个自由节点，顺序不唯一；
 *      如果全程队列大小始终 == 1，说明顺序唯一确定。
 *   5. 如果跑完没环且唯一，输出答案；否则继续读下一条边。
 *
 * 【方案二：传递闭包（最初的写法）】
 *   1. 邻接矩阵 g[i][j] 记录 i < j。
 *   2. 每读一条边，跑一次 Floyd (g[i][k] |= g[j][k])。
 *   3. 【判环】如果 g[i][i] == 1，说明成环，输出矛盾。
 *   4. 【判唯一】统计矩阵中 1 的个数，如果等于 n * (n - 1) / 2，说明任意两点都连通，顺序唯一。
 *
 * 【错误记录 / 核心避坑】
 *   1. 拓扑排序每次跑完后会改变入度，所以必须每次备份 in 数组，不能直接改原数组！
 *   2. 拓扑排序中，“队列大小 > 1”不能直接 break！因为必须先把所有点过一遍，确定没环，才能断定是不唯一，否则可能会漏判环。
 *   3. 只要图没环，信息给不全也会把 n 个点全排完，所以出队数 == n 只能说明没环，不能说明唯一。
 *   4. Floyd 解法只适合 n <= 26 这种极小数据，n 大了会超时。
 */

#include <bits/stdc++.h>
using namespace std;

// 邻接矩阵，graph[i][j]==1=>i<j
int graph[26][26];
int n, m;

// 储存大于x的字母有多少个
int in[26];

bool Update()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (graph[i][j])
            {
                for (int k = 0; k < n; k++)
                {
                    graph[i][k] = graph[i][k] | graph[j][k];
                }
            }
        }
    }

    // 判断更新后是否合法
    for (int i = 0; i < n; i++)
    {
        if (graph[i][i])
            return false;
    }

    return true;
}

int main()
{

    cin >> n >> m;

    for (int i = 0; i < m; i++)
    {
        char x, t, y;
        cin >> x >> t >> y;

        // 给对应点赋值
        graph[x - 'A'][y - 'A'] = 1;

        // 判断更新是否合法
        if (!Update())
        {
            cout << "Inconsistency found after " << i + 1 << " relations.";
            return 0;
        }

        // 计算当前有值点是否足够
        int cnt = 0;
        memset(in, 0, sizeof(in));
        for (int j = 0; j < n; j++)
        {

            for (int k = 0; k < n; k++)
            {
                cnt += graph[j][k];
                in[k] += graph[j][k];
            }
        }

        if (cnt == n * (n - 1) / 2)
        {
            string ans;
            for (int j = 0; j < n; j++)
            {
                for (int k = 0; k < n; k++)
                {
                    if (in[k] == j)
                    {
                        ans += (char)(k + 'A');
                    }
                }
            }
            cout << "Sorted sequence determined after " << i + 1 << " relations: " << ans << ".";
            return 0;
        }
    }

    cout << "Sorted sequence cannot be determined.";
    return 0;
}