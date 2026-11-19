/*
 * P1621 集合
 * 难度：难
 *
 * 本质：反向枚举质数，把它的倍数用并查集串起来，数连通块。
 *
 * 核心操作：
 *   1. 并查集初始化 [a, b]。
 *   2. 埃氏筛思想：枚举 [p, b] 的质数 i。
 *   3. 倍数串联：找 i 在 [a, b] 内的倍数，用 Add 合并。
 *   4. 统计根节点个数。
 *
 * 错误记录：
 *   - 倍数必须 >= a 才能合并，否则串错集合。
 *   - 外层循环用 i，别手滑写成固定的 p。
 *   - 统计时只遍历 [a, b]
 */

#include <bits/stdc++.h>
using namespace std;

int num[100005];

// 查找集合头并更新
int Find(int x)
{
    if (x == num[x])
        return x;

    return num[x] = Find(num[x]);
}

// 添加新关系
void Add(int x, int y)
{
    int f1 = Find(x), f2 = Find(y);

    if (f1 != f2)
    {
        num[f1] = f2;
    }
}

int countSets(int a, int b)
{
    int cnt = 0;
    for (int i = a; i <= b; i++)
    {
        if (num[i] == i)
            cnt++; // 爸爸是自己的，就是一个根
    }
    return cnt;
}

// 判断 x 是否为质数
bool isPrime(int x)
{
    if (x <= 1)
        return false; // 0、1 和负数都不是质数
    if (x == 2)
        return true; // 2 是唯一的偶质数

    // 从 2 枚举到 sqrt(x)，写成 i * i <= x 可以避免浮点运算，速度更快
    for (int i = 2; i * i <= x; i++)
    {
        if (x % i == 0)
            return false; // 只要能被整除，说明有除了 1 和它本身的因子，不是质数
    }
    return true;
}

int main()
{
    int a, b, p;
    cin >> a >> b >> p;

    for (int i = a; i <= b; i++)
        num[i] = i;

    for (int i = p; i <= b; i++)
    {
        if (isPrime(i))
        {
            for (int j = 1; j * i <= b; j++)
            {
                if ((j - 1) * i >= a)
                    Add((j - 1) * i, j * i);
            }
        }
    }

    cout << countSets(a, b);

    return 0;
}

/*自己写的纯模拟，复杂度爆炸了
// 储存各个质因数，并查集
map<int, int> nums;
// 储存数字，按质因数分组
map<int, set<int>> numSet;

int a, b, p;

// 查找集合头并更新
int Find(int x)
{
    if (x == nums[x])
        return x;

    return nums[x] = Find(nums[x]);
}

// 添加新关系
void Add(int x, int y)
{
    int f1 = Find(x), f2 = Find(y);

    if (f1 != f2)
    {
        nums[f1] = f2;
    }
}

int countSets(map<int, int> &nums)
{
    int cnt = 0;
    for (auto &[x, father] : nums)
    {
        if (x == father)
            cnt++; // 爸爸是自己的，就是一个根
    }
    return cnt;
}

// 判断 x 是否为质数
bool isPrime(int x)
{
    if (x <= 1)
        return false; // 0、1 和负数都不是质数
    if (x == 2)
        return true; // 2 是唯一的偶质数

    // 从 2 枚举到 sqrt(x)，写成 i * i <= x 可以避免浮点运算，速度更快
    for (int i = 2; i * i <= x; i++)
    {
        if (x % i == 0)
            return false; // 只要能被整除，说明有除了 1 和它本身的因子，不是质数
    }
    return true;
}

int main()
{
    cin >> a >> b >> p;

    // 获取并储存信息
    for (int i = a; i <= b; i++)
    {
        bool had = false;
        for (int j = p; j <= b; j++)
        {
            if (i % j == 0 && isPrime(j))
            {
                nums.insert({j, j});
                numSet[j].insert(i);
                had = true;
            }
        }
        if (!had)
        {
            nums.insert({i, i});
            numSet[i].insert(i);
        }
    }

    // 并查集合并
    for (auto i = nums.begin(); i != nums.end(); ++i)
    {
        for (auto j = nums.begin(); j != i; ++j)
        {
            for (int k : numSet[j->first])
            {
                // 找到了
                if (numSet[i->first].find(k) != numSet[i->first].end())
                {
                    Add(i->first, j->first);
                    break;
                }
            }
        }
    }

    cout << countSets(nums);

    return 0;
}
    */
