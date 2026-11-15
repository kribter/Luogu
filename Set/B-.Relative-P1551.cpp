/*
 * P1551 亲戚
 * 难度：一般
 * 关键点：并查集，路径压缩
 * 核心思路：递归查询集合头，并更新路上节点的集合头，
 *          添加新关系时考虑两个集合的头即可
 *          判断是否为亲戚看find结果是否一样即可
 * 坑点：记得初始化集合
 */

#include <bits/stdc++.h>
using namespace std;

int a[5005];

// 查找集合头并更新
int Find(int x)
{
    if (x == a[x])
        return x;

    return a[x] = Find(a[x]);
}

// 添加新关系
void Add(int x, int y)
{
    int f1 = Find(x), f2 = Find(y);

    if (f1 != f2)
    {
        a[f1] = f2;
    }
}

int main()
{
    int n, m, p;

    cin >> n >> m >> p;

    // 初始化，每个人都是自己的头
    for (int i = 1; i <= n; i++)
    {
        a[i] = i;
    }

    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> x >> y;
        Add(x, y);
    }

    while (p--)
    {
        int x, y;
        cin >> x >> y;

        if (Find(x) == Find(y))
            cout << "Yes" << '\n';

        else
            cout << "No" << "\n";
    }

    return 0;
}