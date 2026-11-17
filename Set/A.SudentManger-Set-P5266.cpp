/*
 * P5266 【深基17.例6】学籍管理
 * 难度：简单
 * 关键点：map
 * 核心思路：利用基本的map函数
 * 坑点：无
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    map<string, int> sm;

    string name;
    int op, score, n;

    cin >> n;
    while (n--)
    {
        cin >> op;
        switch (op)
        {
        // 插入/修改
        case 1:
            cin >> name >> score;

            sm[name] = score;
            cout << "OK" << endl;

            break;

        // 查询
        case 2:
            cin >> name;

            if (sm.find(name) != sm.end())
            {
                cout << sm[name] << endl;
            }
            else
                cout << "Not found" << endl;
            break;
        // 删除
        case 3:
            cin >> name;
            if (sm.find(name) != sm.end())
            {
                sm.erase(name);
                cout << "Deleted successfully" << endl;
            }
            else
                cout << "Not found" << endl;
            break;
        // 总人数
        case 4:
            cout << sm.size() << endl;
        }
    }

    return 0;
}