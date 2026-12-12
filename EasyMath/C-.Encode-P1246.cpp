/*
 * P1246 [ECNA 1995] 编码
 * 难度：难
 *
 * 本质：
 *   长度固定为 k 的“严格递增单词”等价于从 26 个字母中选 k 个，
 *   方案数为 C(26, k)。求编码 = 更短长度总数 + 同长度中字典序更小的数量 + 1。
 *
 * 核心操作：
 *   1. 杨辉三角预处理组合数 C[i][j]
 *   2. 累加所有长度 < L 的单词数
 *   3. 逐位固定前缀，枚举当前位放一个比目标字符小但比上一位大的字母，
 *      剩余位用 C[25 - x][rest] 补全
 *   4. 最后 +1（编号从 1 开始）
 *
 * 错误记录：
 *   - C 数组第二维开小了（原来是 10），C[i][i] 越界写，导致 TLE/UB
 *   - valid() 末尾漏写 return true，导致合法单词被判非法
 */

#include <bits/stdc++.h>
using namespace std;

// 存组合数
int C[30][30];

void initComb()
{
    // 初始化组合数
    for (int i = 0; i <= 26; i++)
    {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; j++)
        {
            // 递推算法
            C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
        }
    }
}

// 合法性检验
bool valid(const string &s)
{
    int L = s.size();
    if (L < 1 || L > 6)
        return false;

    // 是否在范围内且严格递增
    for (int i = 0; i < L; i++)
    {
        if (s[i] < 'a' || s[i] > 'z')
            return false;
        if (i > 0 && s[i] <= s[i - 1])
            return false;
    }

    return true;
}

int main()
{
    initComb();

    string str;
    cin >> str;

    // 判断是否合法
    if (!valid(str))
    {
        cout << 0 << '\n';
        return 0;
    }

    int L = str.size();
    int ans = 0;

    // 比str短的总数
    for (int k = 1; k < L; k++)
    {
        ans += C[26][k];
    }

    // str在该长度下排第几
    // 同长度逐位枚举
    int prev = -1;
    for (int i = 0; i < L; i++)
    {
        // 当前的字符
        int cur = str[i] - 'a';
        // 还剩下几位
        int rest = L - i - 1;

        // 如果放了一个比前一个大后一个小的字母
        // 会有多少个
        for (int x = prev + 1; x < cur; x++)
        {
            ans += C[25 - x][rest];
        }

        // 更新
        prev = cur;
    }

    // 基1，记得加1回去
    ans += 1;
    cout << ans << '\n';

    return 0;
}