/*
 * P1029 [NOIP 2001 普及组] 最大公约数和最小公倍数问题
 * 难度：一般
 *
 * 本质：
 *   设 gcd(x,y)=g, lcm(x,y)=l, 则 x=g·a, y=g·b 且 gcd(a,b)=1
 *   lcm = g·a·b  ⇒  a·b = l/g = n
 *   条件 "gcd(a,b)=1" 要求 n 的每个不同素因子的全部幂
 *   只能整体归给 a 或 b(不能拆),故方案数 = 2^(n 的不同素因子个数)
 *
 * 核心操作：
 *   1. y % x != 0 → 非法,输出 0
 *   2. n = y / x,试除分解 n,统计不同素因子个数 k
 *   3. 答案 = 1 << k
 *
 * 错误记录：
 *   - 漏判 y % x != 0(非法输入)导致后续 n 非整数分解错误
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int x, y;
    cin >> x >> y;

    // 如果y不是x的倍数
    if (y % x != 0)
    {
        printf("0");
        return 0;
    }

    // 把公约数拿出来
    int n = y / x;

    int k = 0;
    // 试除法，数据范围小，可以直接用
    for (int p = 2; 1LL * p * p <= n; p++)
    {
        if (n % p == 0)
        {
            k++;
            while (n % p == 0)
                n /= p;
        }
    }
    // 以防n是素数
    if (n > 1)
        k++;

    // k ≤ 20,1<<k 不溢出，以2为底数，直接移位当次方
    cout << (1 << k);

    return 0;
}