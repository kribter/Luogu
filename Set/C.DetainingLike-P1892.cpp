/*
 * P1892 [BalticOI 2003] 团伙 (Day 2)
 * 难度：难
 *
 * 本质：普通并查集（朋友）与 种类并查集（敌人）的复合。
 *
 * 核心操作：
 *   1. 初始化大小为 2 * n 的并查集（i 是真身，i + n 是影子/敌人）。
 *   2. 遇到朋友 (F)：直接合并真身 Add(u, v)。
 *   3. 遇到敌人 (E)：拆点合并，Add(u, v + n) 与 Add(v, u + n)。
 *   4. 统计答案：遍历 1~n，找每个人的真实根节点，用 vis 数组去重统计。
 *
 * 错误记录：
 *   1. 统计团伙数量时，千万别直接数 a[i] == i！
 *      因为合并后，真身的总根可能是一个影子节点（比如 1、3、5 连在一起，根是 5）。
 *   2. 也不能直接遍历 2n 统计根，因为会有大量没用的影子节点被算成独立团伙。
 *   3. 正解是：遍历 1~n，用 vis[Find(i)] 记录出现过的真实根，看有多少个不同的根。
 */

#include <bits/stdc++.h>
using namespace std;

int a[40005];

// 查找集合头并更新
int Find(int x)
{
    if (x == a[x])
        return x;

    return a[x] = Find(a[x]);
}

// 合并
void Merge(int x, int y)
{
    int f1 = Find(x), f2 = Find(y);

    if (f1 != f2)
    {
        a[f1] = f2;
    }
}

// 处理影子节点
int countSets(int n)
{
    bool vis[40005] = {false}; // 标记哪些根出现过了
    int cnt = 0;

    for (int i = 1; i <= n; i++)
    {
        int root = Find(i); // 找 i 的最终老大
        if (!vis[root])     // 如果这个老大没被统计过
        {
            vis[root] = true;
            cnt++;
        }
    }
    return cnt;
}

int main()
{
    int n, m;
    char op;
    cin >> n >> m;

    for (int i = 1; i <= 2 * n; i++)
        a[i] = i;

    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> op >> x >> y;

        // 朋友就直接添加
        if (op == 'F')
        {
            Merge(x, y);
        }
        // 敌人就添加影子
        else
        {
            Merge(x, y + n);
            Merge(y, x + n);
        }
    }

    // 输出集合数
    cout << countSets(n) << '\n';

    return 0;
}