/*
 * P2814 家谱
 * 难度：一般
 *
 * 本质：字符串并查集（节点是动态加入的，非一次性初始化）。
 *
 * 核心操作：
 *   1. 用 unordered_map<string, string> 维护父子关系。
 *   2. 遇到 '#'：记录当前父亲。如果他是第一次出现，才把自己设为自己的根。
 *   3. 遇到 '+'：让儿子指向父亲（fa[son] = father）。
 *   4. 遇到 '?'：调用 Find(name) 找根并输出。
 *
 * 错误记录：
 *   1. 遇到 '#' 时，千万不能无脑覆盖 fa[father] = father！
 *      如果这个人之前已经作为儿子出现过，强行重置会切断他和老祖宗的联系。
 *   2. Find 函数必须用 while 迭代找根，防止极长链递归爆栈。
 *   3. 多组查询下，懒初始化（在 Find 里判断是否存在）比提前初始化更安全。
 */

#include <bits/stdc++.h>
using namespace std;

// 哈希表存父子关系，fa[son] = father
unordered_map<string, string> fa;

// 查找最早的祖先
string Find(string x)
{
    // 懒初始化：如果是第一次遇到这个名字，自己就是根
    if (fa.find(x) == fa.end())
    {
        fa[x] = x;
        return x;
    }

    // 迭代找根，防止递归爆栈
    string root = x;
    while (fa[root] != root)
    {
        root = fa[root];
    }

    // 路径压缩：把沿途的节点直接连到根上
    while (fa[x] != root)
    {
        string tmp = fa[x];
        fa[x] = root;
        x = tmp;
    }
    return root;
}

int main()
{
    // 输入输出加速（防 TLE）
    ios::sync_with_stdio(false);
    cin.tie(0);

    string s, father = "";

    // 一直读入，直到文件结束
    while (cin >> s)
    {
        if (s == "$")
            break;

        char type = s[0];          // 提取操作符：#、+、?
        string name = s.substr(1); // 提取名字（去掉第一个字符）

        if (type == '#')
        {
            father = name;
            // 【核心修复点】如果这个人之前没出现过，才初始化自己
            // 否则会覆盖掉他之前作为儿子建立的关系，导致断联
            if (fa.find(father) == fa.end())
            {
                fa[father] = father;
            }
        }
        else if (type == '+')
        {
            // 儿子认爹
            fa[name] = father;
        }
        else if (type == '?')
        {
            // 查询祖先
            cout << name << " " << Find(name) << '\n';
        }
    }

    return 0;
}