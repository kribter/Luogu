/*
 * P1143 进制转换
 * 难度：很简单
 *
 * 本质：进制转化
 *
 * 核心操作：N转10，10转M
 *
 * 错误记录：主函数for循环里面的i--下意识直接写成i++了
 */

#include <bits/stdc++.h>
using namespace std;

// n进制转10进制
int NToTen(string str, int n)
{
    int ans = 0;
    for (int i = 0; i < (int)str.length(); i++)
    {
        int tmp = 0;
        if (str[i] >= '0' && str[i] <= '9')
        {
            tmp = str[i] - '0';
        }
        else
        {
            tmp = str[i] - 'A' + 10;
        }
        ans = ans * n + tmp;
    }

    return ans;
}

// 10转n 注意结果是反序的
string TenToN(int num, int n)
{
    string ans;

    while (num > 0)
    {
        string tmp;

        if (num % n < 10)
        {
            tmp = '0' + num % n;
        }
        else
        {
            tmp = 'A' + num % n - 10;
        }

        num = num / n;
        ans += tmp;
    }

    return ans;
}

int main()
{
    int n, m;
    string str;

    cin >> n >> str >> m;

    string ans = TenToN(NToTen(str, n), m);

    for (int i = ans.length() - 1; i >= 0; i--)
        cout << ans[i];

    return 0;
}