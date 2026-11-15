/*
 * P3370 【模板】字符串哈希
 * 难度：简单，只是作为哈希表的了解
 * 关键点：字符串转哈希值，数据结构的选择
 * 核心思路：利用基base，把一个字符串转化成哈希值
 *          使用链表来记录相同哈希值的字符串
 *          得到哈希值后去链表查询，没有则更新
 * 坑点：无
 */

#include <bits/stdc++.h>
using namespace std;

#define Mod 14323
#define Base 128

// 储存哈希值和字符串的哈希表(有压缩)
vector<string> hashTab[Mod + 2];

string in;

int main()
{
    int n;
    int ans = 0;
    cin >> n;

    while (n--)
    {
        cin >> in;

        // 计算对应哈希值
        int hashv = 1;
        for (int i = 0; in[i]; i++)
        {
            hashv = (hashv * Base + in[i]) % Mod;
        }

        // 检查是否已经存在
        bool had = false;
        for (string s : hashTab[hashv])
        {
            if (s == in)
            {
                had = true;
                break;
            }
        }

        // 没有就添加
        if (!had)
        {
            ans++;
            hashTab[hashv].push_back(in);
        }
    }

    cout << ans;

    return 0;
}