/*
 * P1469 找筷子
 * 难度：一般
 *
 * 本质：
 *
 * 核心操作：
 *
 * 错误记录：
 */

#include <bits/stdc++.h>
#include <cstdio> // 使用 scanf 和 printf
using namespace std;

int main()
{
    int n, tmp;
    // 使用 scanf 读入，比 cin 快很多
    scanf("%d", &n);

    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &tmp);
        sum ^= tmp; // 异或操作，成对的会抵消，最后剩下落单的
    }

    printf("%d\n", sum);
    return 0;

    return 0;
}