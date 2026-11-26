/*
 * P1127 词链
 * 难度：普及/提高-
 *
 * 本质：欧拉路径（一笔画） + 字典序贪心。
 *       把首尾字母看作 26 个点，把单词看作有向边。
 *
 * 核心操作：
 *   1. 建图：首字母 -> 尾字母连一条边，边权记录单词。
 *   2. 统计每个字母的入度和出度。
 *   3. 找起点：如果出度 = 入度 + 1，那就是起点；
 *      如果所有点出度都等于入度（欧拉回路），从字典序最小的有出边的点开始。
 *   4. 把每个点连出的边按单词字典序从小到大排序。
 *   5. DFS 找路径，找到死胡同后把单词压入答案栈（此时是逆序）。
 *   6. 最后把答案逆序输出，用 '.' 连接。
 */

#include <bits/stdc++.h>
using namespace std;

struct Edge
{
    int to;      // 尾字母（指向的点）
    string word; // 单词本身
    bool used;   // 这条边是否被用过
};

vector<Edge> edges;          // 存储所有的边
vector<int> gragh[26];       // 邻接表，存的是边的编号，而不是终点
int in_deg[26], out_deg[26]; // 记录入度和出度
vector<string> ans;          // 记录走过的单词路径
int n;

void dfs(int u)
{
    // 遍历从 u 出发的所有边
    for (int id : gragh[u])
    {
        if (!edges[id].used)
        {
            edges[id].used = true;         // 标记用掉这条边
            dfs(edges[id].to);             // 沿着这条边走到下一个点
            ans.push_back(edges[id].word); // 回溯时记录单词（倒序）
        }
    }
}

int main()
{
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        string s;
        cin >> s;
        int u = s[0] - 'a';     // 首字母
        int v = s.back() - 'a'; // 尾字母

        edges.push_back({v, s, false});
        gragh[u].push_back(edges.size() - 1); // 存边编号
        out_deg[u]++;
        in_deg[v]++;
    }

    // 1. 按字典序给每个点的出边排序
    for (int i = 0; i < 26; i++)
    {
        sort(gragh[i].begin(), gragh[i].end(), [](int a, int b)
             { return edges[a].word < edges[b].word; });
    }

    // 2. 判断是否有解，并寻找起点
    int start = -1;
    int start_cnt = 0, end_cnt = 0;

    for (int i = 0; i < 26; i++)
    {
        if (out_deg[i] - in_deg[i] == 1)
        {
            start = i;
            start_cnt++;
        }
        else if (in_deg[i] - out_deg[i] == 1)
        {
            end_cnt++;
        }
        else if (in_deg[i] != out_deg[i])
        {
            cout << "***\n";
            return 0;
        }
    }

    // 起点或者终点数量不合法
    if (start_cnt > 1 || end_cnt > 1 || (start_cnt != end_cnt))
    {
        cout << "***\n";
        return 0;
    }

    // 如果没有出度比入度大1的点，说明是欧拉回路，找字典序最小的起点
    if (start == -1)
    {
        for (int i = 0; i < 26; i++)
        {
            if (out_deg[i] > 0)
            {
                start = i;
                break;
            }
        }
    }

    // 3. 跑 DFS 找欧拉路径
    dfs(start);

    // 4. 检查是否所有边都被走过了（图是否连通）
    if (ans.size() != n)
    {
        cout << "***\n";
        return 0;
    }

    // 5. 倒序输出
    for (int i = n - 1; i >= 0; i--)
    {
        cout << ans[i];
        if (i > 0)
            cout << ".";
    }
    cout << "\n";

    return 0;
}