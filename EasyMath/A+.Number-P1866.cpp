/*
 * P1866 编号
 * 难度：简单
 *
 * 本质：排序 + 乘法原理（贪心）。
 *
 * 核心操作：读入数据后排序，前面的先选位置.故第i个还剩下m[i]-i个位置
 *          然后乘起来就好了
 *
 * 错误记录：无
P1866 编号 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    int m[1005];

    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> m[i];
    }

    sort(m, m + n);

    long ans = 1;

    for (int i = 0; i < n; i++)
    {
        ans *= (m[i] - i);
        ans %= 1000000007;
        if (ans == 0)
            break;
    }

    cout << ans;

    return 0;
}