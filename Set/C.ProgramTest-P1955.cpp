/*
 * P1955 [NOI2015] 程序自动分析
 * 难度：难
 *
 * 本质：普通并查集 + 离散化（或 map 替代）。处理相等与不等的矛盾问题。
 *
 * 核心操作：
 *   1. 将输入的条件分成两组：相等的条件 (eq) 和 不等的条件 (neq)。
 *   2. 离散化（或用 map）：因为数字最大到 10^9，不能开固定数组，用 map 充当并查集。
 *   3. 先处理所有相等的条件：把 eq 里的数两两 Merge。
 *   4. 再处理所有不等的条件：遍历 neq，如果 Find(u) == Find(v)，说明冲突了，输出 NO。
 *
 * 错误记录：
 *   1. Find 函数死循环：用 map 时，初始化条件不能只写 numSet[x] == 0，
 *      必须加上 x == numSet[x]（自己指向自己），否则查根时会死循环爆栈。
 *   2. 递归爆栈：Find 如果用递归写，记得关注退出条件
 *   3. 输出大小写：题目要求 "YES" 和 "NO"，别写成 "Yes" 或 "No"。
 */

#include <bits/stdc++.h>
using namespace std;

vector<pair<int, int>> eq;
vector<pair<int, int>> neq;
map<int, int> numSet;

void Clear()
{
    eq.clear();
    neq.clear();
    numSet.clear();
}

// 查找集合头并更新
int Find(int x)
{
    // 记得关心退出条件，不然退不出来会一直递归爆栈
    if (0 == numSet[x] || x == numSet[x])
    {
        numSet[x] = x;
        return x;
    }

    return numSet[x] = Find(numSet[x]);
}

// 合并
void Merge(int x, int y)
{
    int f1 = Find(x), f2 = Find(y);

    if (f1 != f2)
    {
        numSet[f1] = f2;
    }
}

int main()
{
    int t;
    int n, i, j, e;

    cin >> t;

    while (t--)
    {
        // 初始化
        cin >> n;
        Clear();

        while (n--)
        {
            cin >> i >> j >> e;
            // 相等关系
            if (e)
                eq.push_back({i, j});
            // 不等关系
            else
                neq.push_back({i, j});
        }

        // 先合并
        for (auto link : eq)
        {
            Merge(link.first, link.second);
        }

        // 再去找冲突
        bool flag = true;
        for (auto link : neq)
        {
            if (Find(link.first) == Find(link.second))
            {
                cout << "NO" << endl;
                flag = false;
                break;
            }
        }
        if (flag)
        {
            cout << "YES" << endl;
        }
    }

    return 0;
}