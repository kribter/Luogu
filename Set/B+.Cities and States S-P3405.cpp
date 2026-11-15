/*
 * P3405 [USACO16DEC] Cities and States S
 * 难度：难
 * 关键点：哈希表（拉链法）、字符串特征提取、map 计数
 * 核心思路：
 *   1. 把城市前两字母与州名拼接，作为该城市的“特征串”。
 *   2. 如果两个城市能配对，它们的特征串必然互为“倒置”。
 *   3. 外层数组用哈希值定位桶，内层用 map 记录特征串及其出现的次数。
 *   4. 查表找倒置特征串出现过几次，ans 就加几次；然后把自己存入表中。
 * 坑点：
 *   1. 【致命审题】如果城市前缀 == 州名，它永远无法跨州配对，必须直接跳过！
 *      否则它会自己匹配自己，或者和同州非法项匹配，导致答案偏大。
 *   2. map 查表时必须用 count/find 判空，防止用 [] 凭空插入大量值为 0 的垃圾节点。
 *   3. 哈希 Mod 尽量取大质数（如 200003），Base 取 131，防止冲突过多导致 TLE。
 */

#include <bits/stdc++.h>
using namespace std;

#define Mod 200003
#define Base 131

// 储存哈希值和字符串的哈希表(有压缩)
map<string, int> hashTab[Mod + 2];

int ans = 0;

int getHash(string str)
{
    // 计算哈希
    int hash = 0;
    for (int i = 0; str[i]; i++)
    {
        hash = (hash * Base + str[i]) % Mod;
    }

    return hash;
}

void Input()
{
    string s1, s2;
    cin >> s1 >> s2;

    // 取前两个字母和代号用于查找,倒过来用于加入
    string str1, str2;
    str1 = s2 + s1.substr(0, 2);
    str2 = s1.substr(0, 2) + s2;

    // 如果一样说明在同一个州，不符合条件
    if (str1 == str2)
        return;

    // 计算哈希
    int h1 = getHash(str1), h2 = getHash(str2);

    if (hashTab[h1].count(str1))
    {
        ans += hashTab[h1][str1];
    }
    hashTab[h2][str2]++;
}

int main()
{
    int n;
    cin >> n;

    while (n--)
    {
        Input();
    }

    cout << ans;

    return 0;
}