/*
 * P3913 车的攻击
 * 难度：一般
 *
 * 本质：容斥公式 (r+c)n−rc。
 *
 * 核心操作：记录行和列各有多少个数
 *
 * 错误记录：当数据量过大时
 *          由于set底层是红黑树，插入输出较慢，会花很多时间
 *          要用简单的vecto
 *          >>记得看数据量的大小！！！
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;

    // 边长是n，有k个棋子
    cin >> n >> k;

    vector<int> row(k), col(k);

    for (int i = 0; i < k; i++)
    {
        cin >> row[i] >> col[i];
    }

    // 先排序
    sort(row.begin(), row.end());

    // unique（）：把相邻重复元素移到后面；
    //              返回有效区间的末尾；
    // erase（）：把后面的垃圾全部删掉。
    row.erase(unique(row.begin(), row.end()), row.end());

    sort(col.begin(), col.end());
    col.erase(unique(col.begin(), col.end()), col.end());

    long long r = row.size();
    long long c = col.size();

    long long ans = (r + c) * n - r * c;

    cout << ans;

    return 0;
}