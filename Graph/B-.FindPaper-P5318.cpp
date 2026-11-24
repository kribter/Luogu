/*
 * P5318 【深基18.例3】查找文献
 * 难度：一般
 *
 * 本质：图的 DFS（深搜）与 BFS（广搜）模板。
 *
 * 核心操作：
 *   1. 用 vector<int> p[N] 存图（邻接表）。
 *   2. 因为要求优先访问编号小的节点，读入后必须对每个 p[i] 进行 sort 排序。
 *   3. DFS：进函数先标记并输出，再遍历没访问过的邻居递归。
 *   4. BFS：用 queue，入队时标记并输出，循环取出队头并扩展邻居。
 *   5. 注意两次遍历前，u 数组都要清空，且起点要提前标记或入队时标记。
 *
 * 错误记录：
 *   - 忘记对邻接表排序，导致遍历顺序不对。
 *   - 忘记清空 u 数组，导致 BFS 什么都没输出。
 *   - 起点没有提前标记，导致起点被重复访问或死循环。
 */

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> p[100005];
bool u[100005];

void DFS(int x)
{
    u[x] = true;
    cout << x << ' ';

    for (unsigned i = 0; i < p[x].size(); i++)
    {
        if (!u[p[x][i]])
        {
            u[p[x][i]] = true;
            DFS(p[x][i]);
        }
    }
}

void BFS(int x)
{
    queue<int> q;
    u[x] = true;
    q.push(x);

    while (!q.empty())
    {
        int tmp = q.front();
        cout << tmp << ' ';
        q.pop();

        for (unsigned i = 0; i < p[tmp].size(); i++)
        {
            if (!u[p[tmp][i]])
            {
                u[p[tmp][i]] = true;
                q.push(p[tmp][i]);
            }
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
        p[a].push_back(b);
    }

    for (int i = 1; i <= n; i++)
    {
        sort(p[i].begin(), p[i].end());
    }

    DFS(1);
    cout << '\n';

    // 清空标记
    memset(u, false, sizeof(u));

    BFS(1);

    return 0;
}