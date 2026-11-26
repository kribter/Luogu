/*
 * P1113 [USACO02FEB] 杂务
 * 难度：一般
 *
 * 本质：DAG（有向无环图）上的最长路 DP。
 *
 * 核心操作：
 *   1. 读入数据：记录每个任务自身的耗时 spendtime[i]，并把前置任务存入 gragh[i]。
 *   2. 顺序遍历 1 ~ n（题目保证输入是拓扑序，即前置任务编号一定小于当前任务）。
 *   3. 遍历当前任务的所有前置任务，找到它们中最大的完成时间 tmp。
 *   4. 当前任务的完成时间 = 自身耗时 + tmp。
 *   5. 滚动更新全局最大值 ans。
 *
 * 错误记录：
 *   1. 【大乌龙】误以为 while (cin >> x && x != 0) 会把 0 也 push_back 进 vector，
 *      导致长度 +1，所以在 for 循环里自作聪明写了 j < sz - 1，结果漏掉了最后一个前置任务。
 *      实际上 x != 0 条件是在进入循环体前判断的，0 根本不会被存进去！
 *   2. 题目只要求输出最终的最少时间 ans，不要画蛇添足把所有 spendtime 都输出。
 */

#include <bits/stdc++.h>
using namespace std;

// 至少花费的时间
int spendtime[10005];

// 图
vector<int> gragh[10005];

int n;

int main()
{
    cin >> n;

    // 处理输入
    for (int i = 1; i <= n; i++)
    {
        int id, t;
        cin >> id >> t;
        spendtime[id] = t;

        int x;
        while (cin >> x && x != 0)
        {
            gragh[id].push_back(x);
        }
    }

    int ans = 0;
    // 对于每个节点
    for (int i = 1; i <= n; i++)
    {
        int tmp = 0;
        // 找前置任务最大值
        for (int j = 0, sz = gragh[i].size(); sz > 0 && j < sz; j++)
        {
            if (spendtime[gragh[i][j]] > tmp)
            {
                tmp = spendtime[gragh[i][j]];
            }
        }
        // 给出当前任务至少需要时间
        spendtime[i] += tmp;

        // 更新当前最大值
        if (ans < spendtime[i])
            ans = spendtime[i];
    }

    cout << ans;

    return 0;
}