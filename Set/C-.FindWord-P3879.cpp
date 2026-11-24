/*
 * P3879 [TJOI2010] 阅读理解
 * 难度：难
 *
 * 本质：倒排索引（单词 -> 文章编号列表）+ 在线去重。
 *
 * 核心操作：
 *   1. 读入每篇文章时，用 unordered_map<string, vector<int>> 建立单词到文章编号的映射。
 *   2. 去重绝招：判断 dic[tmp].back() != i，如果末尾不是当前文章编号，说明是本篇第一次出现，才 push_back(i)。
 *   3. 查询时用 find() 查找，防止自动创建空 vector。
 *   4. 输出时用一个 bool first 控制空格，保证行末没有多余空格。
 *
 * 错误记录：
 *   - 别用 vector<set> 或 map<string, set>，不仅慢，而且红黑树节点极度吃内存，容易 MLE。
 *   - 查询千万别直接用 dic[tmp]，如果没查到会凭空建一个空 vector 污染数据。
 *   - 行末空格问题：输出最后一个数字后不应该再输出空格，用 first 标记完美解决。
 */

#include <bits/stdc++.h>
using namespace std;

unordered_map<string, vector<int>> dic;

int main()
{
    int n, l;
    cin >> n;

    for (int i = 1; i <= n; i++)
    {
        cin >> l;
        string tmp;
        while (l--)
        {
            cin >> tmp;
            // 在线去重：如果空，或者上一个记录的文章编号不是当前编号 i
            if (dic[tmp].empty() || dic[tmp].back() != i)
            {
                dic[tmp].push_back(i);
            }
        }
    }

    int m;
    cin >> m;
    while (m--)
    {
        string tmp;
        cin >> tmp;

        // 用 find 查表，避免 dic[tmp] 自动创建空节点
        auto it = dic.find(tmp);
        if (it != dic.end())
        {
            bool first = true;
            for (int id : it->second)
            {
                if (!first)
                    cout << ' ';
                cout << id;
                first = false;
            }
        }
        cout << '\n';
    }

    return 0;
}