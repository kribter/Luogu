/*
 * P1069 [NOIP 2009 普及组] 细胞分裂
 * 难度：一般
 *
 * 本质: 把 m1^m2 分解成质因子及所需指数，
 *      对每个 s_i 检查是否包含这些质因子，并计算最小时间。
 *
 * 核心操作: 分解 m1，指数乘 m2；
 *          对每个 s_i，只检查 m1 的质因子在 s_i 中的指数；
 *          时间取 max(ceil(need / have))。
 *
 * 错误记录：1. 原代码对照 sPrimeF 时 id 越界判断写成 id > size，
 *          应为 id >= size；且 break 只跳出 while，后续仍访问 sPrimeF[id]。
 *          2. 对每个 s_i 完整分解到 sqrt(s_i)，n=10000 时可能 TLE。
 *          只需检查 m1 的质因子，不需要分解 s_i 的所有质因子。
 *          3.输入里面有一个爆int的东西
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, m1, m2;
    cin >> n >> m1 >> m2;

    // 如果m1是1，那就直接可以
    if (m1 == 1)
    {
        cout << 0;
        return 0;
    }

    // 把m1的m2次方的质因数和次数分解出来
    vector<pair<int, int>> mPrimeF;
    int x = m1;
    for (int p = 2; 1LL * p * p <= x; p++)
    {
        if (x % p != 0)
            continue;
        int e = 0;
        while (x % p == 0)
        {
            x /= p;
            e++;
        }
        // 有m2次方，要乘一个m2
        mPrimeF.push_back({p, e * m2});
    }
    if (x > 1)
        mPrimeF.push_back({x, m2});

    int ans = 0x7fffffff;
    for (int i = 0; i < n; i++)
    {
        vector<pair<int, int>> sPrimeF;
        long long s;
        cin >> s;

        /*更好的做法：不用分解所有的质因数，降低了时间复杂度
        int time = 0;
        bool ok = true;

        for (auto &pr : fac)
        {
            int p = pr.first;
            int need = pr.second;

            int have = 0;
            long long t = s;
            while (t % p == 0)
            {
                t /= p;
                have++;
            }

            if (have == 0)
            {
                ok = false;
                break;
            }

            time = max(time, (need + have - 1) / have);
        }

        if (ok)
            ans = min(ans, time);*/

        // 分解s的
        x = s;
        for (int p = 2; 1LL * p * p <= x; p++)
        {
            if (x % p != 0)
                continue;
            int e = 0;
            while (x % p == 0)
            {
                x /= p;
                e++;
            }
            sPrimeF.push_back({p, e});
        }
        if (x > 1)
            sPrimeF.push_back({x, 1});

        // 然后开始对照
        int id = 0;
        int time = 0;

        // 判断集合是否为空
        if (sPrimeF.size() == 0)
            continue;

        for (pair<int, int> tmp1 : mPrimeF)
        {

            // 找到第一个不比当前因子小的
            while (tmp1.first > sPrimeF[id].first)
            {
                id++;
                // 判断是否id越界
                if (id >= (int)sPrimeF.size())
                {
                    time = 0;
                    break;
                }
            }

            // 如果是相等的,就计算时间
            if (tmp1.first == sPrimeF[id].first)
            {
                time = max(time, (tmp1.second + sPrimeF[id].second - 1) / sPrimeF[id].second);
            }
            // 不相等就说明做不到
            else
            {
                time = 0;
                break;
            }
        }

        // 更新
        if (time)
            ans = min(ans, time);
    }

    if (ans == 0x7fffffff)
        cout << -1;
    else
        cout << ans;

    return 0;
}
