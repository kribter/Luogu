/*
 * P1017 [NOIP 2000 提高组] 进制转换
 * 难度：一般
 *
 * 本质：数字的表示
 *
 * 核心操作：模运算，余数的取值范围是0到base的绝对值减-1
 *
 * 错误记录：无
 */

#include <bits/stdc++.h>
using namespace std;

string TenToN(int n, int base)
{
    string ans;

    while (n != 0)
    {
        int p, l;
        p = n / base;

        while (n < p * base)
        {
            p++;
        }

        l = n - p * base;
        n = p;

        if (l < 10)
            ans += (l + '0');
        else
            ans += (l - 10 + 'A');
    }

    return ans;
}

int main()
{
    int n, base;
    cin >> n >> base;

    string ans = TenToN(n, base);

    cout << n << '=';
    for (int i = ans.length() - 1; i >= 0; i--)
    {
        cout << ans[i];
    }

    printf("(base%d)", base);

    return 0;
}