/*
 * P4305 [JLOI2011] 不重复数字
 * 难度：一般
 *
 * 本质：边读边判，用哈希表去重并保留首次出现顺序。
 *
 * 核心操作：
 *   1. 每组数据前清空哈希表：st.clear()。
 *   2. 边读入边判断：if (st.count(x) == 0) 则输出 x，并 st.insert(x)。
 *   3. 如果已存在，直接 continue 跳过。
 *   4. （可选）加上 ios 加速，防止数据量大时 cin 超时。
 *
 * 错误记录：
 *   - 千万不要先全部存进去再遍历 set，因为 set 会自动排序，原顺序会乱！
 *   - 多组数据一定要 clear()，否则上一组的数据会污染下一组。
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    unordered_set<int> nums;

    int T, n;
    cin >> T;

    while (T--)
    {
        nums.clear();
        cin >> n;
        int tmp;

        while (n--)
        {
            cin >> tmp;

            if (nums.count(tmp))
            {
                continue;
            }
            else
            {
                cout << tmp << ' ';
                nums.insert(tmp);
            }
        }
        cout << '\n';
    }

    return 0;
}