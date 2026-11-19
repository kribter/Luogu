/*
 * P1525 [NOIP 2010 提高组] 关押罪犯
 * 难度：难
 *
 * 本质：将“最大冲突最小化”转化为从大到小贪心，利用“拆点并查集”把敌对关系转化为同伙关系。
 *
 * 【为什么需要辅助变量(拆点)？】
 *   普通并查集只会处理“合并(在一起)”，处理不了“分离(不能在一起)”。
 *   拆点魔法：给每个人 i 造一个“影子分身”(i + n)。
 *   i 代表第一监狱，i + n 代表第二监狱。
 *   遇到仇人 (u, v) 时，u 必须和 v 的影子(v + n)在一起，v 必须和 u 的影子(u + n)在一起。
 *   这样就把“敌人不能在一起”完美转化成了并查集擅长的“朋友必须在一起”。
 *
 * 核心操作：
 *   1. 将所有仇恨边按怨气值从大到小排序。
 *   2. 初始化大小为 2 * n 的并查集（i 是真身，i + n 是分身）。
 *   3. 遍历排序后的边 (u, v)：若 Find(u) == Find(v)，说明前面的关系已经逼他们真身同处一室了，当前怨气值即为答案，输出并 return 0。
 *   4. 若没冲突，执行拆点合并：Add(u, v + n) 和 Add(v, u + n)。
 *   5. 所有边遍历完都没冲突，输出 0。
 *
 * 错误记录：
 *   - 并查集数组初始化的循环必须跑到 2 * n！只跑到 n 会导致影子分身没初始化，直接错乱。
 *   - 如果所有仇人都能完美错开，最后千万别忘了输出 0（不输出就 WA）。
 *   - 存边的结构体排序 cmp 必须写 >（从大到小）。
 */

#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int u, v, c; // u和v是罪犯编号，c是怨气值
};

Node edge[100005]; // 假设 M 最大是 10^5
int a[40005];

// 自定义比较函数：按 c 从大到小排
bool cmp(Node a, Node b)
{
    return a.c > b.c;
}

// 查找集合头并更新
int Find(int x)
{
    if (x == a[x])
        return x;

    return a[x] = Find(a[x]);
}

// 添加新关系
void Add(int x, int y)
{
    int f1 = Find(x), f2 = Find(y);

    if (f1 != f2)
    {
        a[f1] = f2;
    }
}

int main()
{
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= 2 * n; i++)
        a[i] = i;

    for (int i = 0; i < m; i++)
    {
        cin >> edge[i].u >> edge[i].v >> edge[i].c;
    }
    sort(edge, edge + m, cmp);

    for (int i = 0; i < m; i++)
    {
        int x = edge[i].u, y = edge[i].v;

        // 是否不可避免
        if (Find(x) == Find(y))
        {
            cout << edge[i].c;
            return 0;
        }

        // 新增关系
        Add(x, y + n);
        Add(y, x + n);
    }
    cout << 0 << '\n';

    return 0;
}