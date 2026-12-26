/*
 * P1835 素数密度
 * 难度：一般
 *
 * 本质：欧拉筛+埃式筛
 *
 * 核心操作：获得上界Max=根号R
 *          用欧拉筛筛出比Max小的所有质数
 *          然后用这些质数去埃式筛L和R之间的所有合数
 *          然后统计还剩下的数数量并输出
 *
 * 错误记录：1.变量名取max导致max()函数用不了
 *          2.没有注意到可能的数字越界问题，导致溢出变成负数，错误访问数组导致RE
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int L, R;
    cin >> L >> R;

    // 求出上界
    int Max = sqrt(R) + 1;

    // 储存比max小的所有质数
    vector<int> primes;
    primes.reserve(60000);

    // 标记是否为质数,false表示是质数
    vector<bool> isComposite(Max + 1, false);

    // 欧拉筛
    for (int i = 2; i < Max; i++)
    {
        // 把是质数的放进primes里面
        if (!isComposite[i])
        {
            primes.push_back(i);
        }

        // 筛
        for (int p : primes)
        {
            // 1LL是为了直接转成longlong
            long long v = 1LL * i * p;

            if (v > Max)
                break;

            // 标记为非质数
            isComposite[v] = true;

            // 如果i里面有p为因子，说明最小因子是p，下一次循环的p必然不是v的最小因子
            if (i % p == 0)
                break;
        }
    }

    // 区间内质数标记
    vector<bool> isPrimes(R - L + 1, true);

    // 1不是质数
    if (L == 1)
        isPrimes[0] = false;

    // 埃式筛
    for (int p : primes)
    {
        // i至少取2
        for (long long i = max((((long long)L + p - 1) / p), 2ll); i * p <= R; i++)
        {
            isPrimes[i * p - L] = false;
        }
    }

    int ans = 0;
    for (int i = 0; i < R - L + 1; i++)
    {
        if (isPrimes[i])
        {
            ans++;
            // printf("%d\n", i);
        }
    }

    printf("%d", ans);

    return 0;
}