/*
 * P2638 安全系统
 * 难度：难
 *
 * 本质：
 *   0 和 1 的放置互相独立，分别计算“把不超过 a 个 0 分到 n 个有编号储存区”
 *   和“把不超过 b 个 1 分到 n 个有编号储存区”的方案数，再相乘。
 *   每个储存区可以同时放 0 和 1，第 i 个区的内容由 (x_i, y_i) 唯一确定，
 *   所以 0 的方案与 1 的方案可以自由组合，不会重复也不会遗漏。
 *
 * 核心操作：
 *   1. 对 0 做 DP：
 *      f[i][j] = 前 i 个储存区恰好用了 j 个 0 的方案数
 *      初始化 f[0][0] = 1
 *      转移 f[i][j] = sum_{u=0..j} f[i-1][j-u]
 *        其中 u 表示第 i 个储存区放 u 个 0
 *   2. 因为 0 可以不用完，0 的总方案数为 sum_{j=0..a} f[n][j]
 *   3. 对 1 做完全相同的 DP，得到 1 的总方案数
 *   4. 两者相乘即为答案
 *   5. 答案可能超过 long long，使用 __int128 存储，手写 print128 输出
 *
 * 错误记录：
 *   - 直接用 long long 存答案会溢出：
 *       最大约 C(50,25)^2 ≈ 1.6e28，超过 long long 上限 9.2e18
 *     应使用 __int128（GCC 扩展类型，最大约 1.7e38）
 *   - __int128 不支持 cin / cout，必须手写输入输出函数
 *   - 计算组合数时若先乘阶乘再除也会中途溢出，故本解法用 DP 避免组合数
 *   - 若把储存区当成无标号，会错误地去重，导致答案偏小；
 *     本题储存区有编号，交换两个区的内容算不同方案
 */

#include <bits/stdc++.h>
using namespace std;

// 计算：把不超过 m 个相同物品，分到 n 个有编号盒子的方案数
__int128 distribute(int n, int m)
{
    // f[i][j]：前 i 个盒子，恰好用了 j 个物品
    vector<vector<__int128>> f(n + 1, vector<__int128>(m + 1, 0));
    f[0][0] = 1;

    // DP 更新：枚举第 i 个盒子放 u 个物品
    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j <= m; j++)
        {
            for (int u = 0; u <= j; u++)
            {
                f[i][j] += f[i - 1][j - u]; // 相当于此时第j个盒子里放了u个
            }
        }
    }

    // 物品可以不用完，累加恰好用 0..m 个的方案数
    __int128 sum = 0;
    for (int j = 0; j <= m; j++)
    {
        sum += f[n][j];
    }
    return sum;
}

// __int128 没有重载 <<，需要手写输出
void print128(__int128 x)
{
    if (x == 0)
    {
        cout << 0;
        return;
    }
    string s;
    while (x > 0)
    {
        s.push_back('0' + x % 10);
        x /= 10;
    }
    // 反转
    reverse(s.begin(), s.end());
    cout << s;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;

    // 0 和 1 独立，分别计算后相乘
    __int128 ans = distribute(n, a) * distribute(n, b);
    print128(ans);
    cout << '\n';

    return 0;
}