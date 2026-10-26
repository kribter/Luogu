// fromP1827，美国血统

#include <bits/stdc++.h>
using namespace std;

void pre(string behind, string in)
{
    // 为空则结束
    if (behind.empty())
        return;

    // 根节点
    char root = behind.back();

    // 中序根节点位置
    int pos = in.find(root);

    // 后序序左子树
    string behindL = behind.substr(0, pos);
    // 后序右子树
    string behindR = behind.substr(pos, behind.length() - pos - 1);

    // 中序左子树,sub的第一个参数是开始位置，第二个参数是取多少个！！！
    string inL = in.substr(0, pos);
    // 中序右子树
    string inR = in.substr(pos + 1);

    // 输出根节点
    cout << root;

    // 左子树
    pre(behindL, inL);

    // 右子树
    pre(behindR, inR);
}

int main()
{
    // 中序
    string in;

    // 前序
    string behind;

    // 处理输入
    cin >> in >> behind;

    // 开始前序遍历
    pre(behind, in);

    return 0;
}