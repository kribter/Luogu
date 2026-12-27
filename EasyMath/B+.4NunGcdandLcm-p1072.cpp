/*
 * P1072 [NOIP 2009 提高组] Hankson 的趣味题
 * 难度：一般
 *
 * 本质：枚举最大公倍数的所有因数，并检查这个因数是否符合条件
 *
 * 核心操作：
 * 由 lcm(x,b0)=b1 可知 x | b1，
 * 枚举 b1 的约数对 (i, b1/i)，分别验证两个条件，
 * 1.gcd(x,a0)=a1,2.lcm(x,b0)=b1
 * 平方数时用 k != i 避免重复计数。
 *
 * 错误记录：因子是一对的，要考虑i和b1/i两个东西
 */

#include <bits/stdc++.h>
using namespace std;

long long Gcd(long long x, long long y)
{
    long long tmp;
    while (y)
    {
        tmp = x % y;
        x = y;
        y = tmp;
    }
    return x;
}

int main()
{
    int n;
    int a0, a1, b0, b1;
    cin >> n;

    while (n--)
    {
        int ans = 0;
        cin >> a0 >> a1 >> b0 >> b1;

        // 枚举b1的因数
        for (long long i = 1; i * i <= b1; i++)
        {
            // printf("%d\n", i * a1);

            if (b1 % i != 0)
                continue;

            long long k = b1 / i;

            if (Gcd(i, a0) == a1 && i / Gcd(i, b0) * b0 == b1)
                ans++;

            if (k != i && Gcd(k, a0) == a1 && k / Gcd(k, b0) * b0 == b1)
                ans++;
        }

        printf("%d\n", ans);
    }

    return 0;
}