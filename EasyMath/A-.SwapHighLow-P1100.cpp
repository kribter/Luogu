/*
 * P1100 高低位交换
 * 难度：简单
 *
 * 本质：一次左移取高位，右移取低位
 *
 * 核心操作：数字的移位
 *
 * 错误记录：忘记考虑int中的负数情况了，要用unsigned
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    unsigned n;
    cin >> n;

    unsigned high, low;
    high = n >> 16;
    low = n << 16;

    cout << high + low;

    return 0;
}