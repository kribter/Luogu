/*
 * P1305 新二叉树
 * 难度：一般
 * 关键点：二叉树的前序遍历、数组建树
 * 核心思路：
 *   用数组模拟二叉树，下标对应字母（a->1, b->2 ... z->26）。
 *   边读入边建树，记录根节点（第一行的一定是根）。
 *   从根节点开始递归：先输出自己，再遍历左子树，最后遍历右子树（前序遍历）。
 * 坑点：
 *   1. 空节点 '*' 的处理（利用 ASCII 码算出负数，<=0 拦截，非常巧妙）；
 *   2. 数据保证第一行是根节点，不需要去判断谁是入度为 0 的点。
 */

#include <bits/stdc++.h>
using namespace std;

struct
{
    int left, right;
} a[30];

// 前序
void pre(int head)
{
    if (head <= 0)
        return;

    // 数字转字符串
    cout << (char)(head + 'a' - 1);
    pre(a[head].left);
    pre(a[head].right);
}

int main()
{
    int n;
    cin >> n;

    int head = 0;

    while (n--)
    {
        string s;
        cin >> s;

        // 字符串转数字
        if (!head)
            head = s[0] - 'a' + 1;
        a[s[0] - 'a' + 1].left = s[1] - 'a' + 1;
        a[s[0] - 'a' + 1].right = s[2] - 'a' + 1;
    }

    pre(head);

    return 0;
}