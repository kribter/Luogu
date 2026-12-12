/*
 * P2789 直线交点数
 * 难度：难
 *
 * 本质：动态规划（DP）
 *
 * 核心操作：把i条直线分成两部分
 *          j条是新加入的互相平行的（互相没有交点）
 *          k条是剩下的（既原有的直线）-有多少个交点可以用之前的结果查到
 *          这样会产生j*k+dp[k]个交点
 *          然后插入到dp[i]中，表示一种节点取值
 *          最后看dp[n]有多少个取值（size）就好了
 *
 * 错误记录：set忘记写<>的类型了
 */

#include <bits/stdc++.h>
using namespace std;

// 交点dp
set<int> dp[30];

int main()
{
    int n;
    cin >> n;

    // 初始化0条为0
    dp[0].insert(0);

    // dp
    // 若现在有i条平行线
    for (int i = 1; i <= n; i++)
    {
        // 假设加入j条平行直线
        for (int j = 1; j <= i; j++)
        {
            // 原来（i-j）会有的交点数量
            for (int k : dp[i - j])
            {
                // 总交点数
                dp[i].insert(j * (i - j) + k);
            }
        }
    }

    cout << dp[n].size();

    return 0;
}