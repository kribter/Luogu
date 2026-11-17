/*
 * P5250 【深基17.例5】木材仓库
 * 难度： 一般
 * 关键点：set的使用
 * 核心思路：
 *   用 set 维护仓库里的木材长度（自动去重、自动排序）。
 *   操作1：直接用 find 查重，存在则提示，不存在则 insert。
 *   操作2：找最接近 length 的木材。
 *          用 lower_bound 找到第一个 >= length 的迭代器 i；
 *          用 j 记录 i 的前驱（即第一个 < length 的迭代器）。
 *          比较 i 和 j 距离 length 的差值，取距离更小的那个。
 *          题目要求距离相同时取较短（较小）的，所以比较时用严格的 <。
 *          输出后将 j 从 set 中 erase 即可。
 * 坑点：前驱和后驱的查找，基本函数的使用
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    // 数据结构 set-集合 默认递增的一棵红黑树
    set<int> ds;

    int n;
    cin >> n;

    int length, op;
    while (n--)
    {
        cin >> op >> length;

        // 查询
        if (op == 1)
        {
            // 查找返回的是坐标
            if (ds.find(length) != ds.end())
            {
                cout << "Already Exist" << endl;
            }
            else
            {
                ds.insert(length);
            }
        }
        else
        {
            if (ds.empty())
                cout << "Empty" << endl;
            else
            {
                set<int>::iterator i = ds.lower_bound(length), j = i;
                if (j != ds.begin())
                    j--;
                if (i != ds.end() && (*i) - length < length - (*j))
                    j = i;

                cout << (*j) << endl;
                ds.erase(j);
            }
        }
    }

    return 0;
}