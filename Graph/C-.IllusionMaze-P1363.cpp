/*
/*
 * P1363 幻象迷宫
 * 难度：难
 *
 * 本质：无限循环地图上的 BFS。利用“相对坐标（查图）”与“绝对坐标（记位移）”判断是否存在无限远的路径。
 *
 * 核心操作：
 *   1. 坐标转换：绝对坐标 (nx, ny) 不断向外延伸，相对坐标 (rx, ry) 映射回原图。
 *      负数取模神技：rx = (nx % n + n) % n;
 *   2. 状态记录：vis[rx][ry] 存一个 pair 记录首次到达该点的【绝对坐标】。
 *   3. 判环：相同相对坐标被【不同的绝对坐标】踩中，说明发生了跨地图位移，直接输出 Yes。
 *   4. 初始化：memset(vis, 0x3f, sizeof(vis))，将所有坐标初始化为极大值 INF。
 *
 * 错误记录：
 *   1. 【致命 MLE】千万别用 -1 作为“未访问”的初始值！
 *      因为向左或向上走，绝对坐标 nx, ny 完全可能是负数 (-1)。若用 -1 判断，程序会以为没来过，导致无限入队，队列爆炸（MLE/TLE）。
 *   2. 【代码美学】不要硬塞 bool vised。直接把 vis 数组灌满无穷大 0x3f3f3f3f，
 *      只要 vis[rx][ry].first == INF 就说明没来过，同时省去了结构体和多余标记。
 *   3. 队列里存的是绝对坐标，因为只有绝对坐标才能推算出无限远的偏移量。
 */

#include <bits/stdc++.h>
using namespace std;

// 迷宫
char maze[1505][1505];

// 记录到达相对位置 (x, y) 时的绝对坐标
struct Point
{
    int rx;
    int ry;
    bool vised;
};
Point vis[1505][1505];

// 起点
pair<int, int> start;

// 下一个
int tx[4] = {-1, 1, 0, 0};
int ty[4] = {0, 0, -1, 1};

int main()
{
    int n, m;
    while (cin >> n >> m)
    {
        bool flag = false;

        // 输入
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                cin >> maze[i][j];
                // 记录起点
                if (maze[i][j] == 'S')
                    start = {i, j};
            }
        }

        // 重置
        memset(vis, 0, sizeof(vis));

        // 从起点开始BFS
        queue<pair<int, int>> q;
        q.push(start);
        vis[start.first][start.second].rx = start.first;
        vis[start.first][start.second].ry = start.second;
        vis[start.first][start.second].vised = true;

        while (!q.empty() && !flag)
        {
            int sx, sy;
            sx = q.front().first;
            sy = q.front().second;
            q.pop();

            // 真实坐标
            int nx, ny;
            // 相对坐标
            int rx, ry;

            for (int i = 0; i < 4; i++)
            {
                nx = sx + tx[i];
                ny = sy + ty[i];

                // 获得相对坐标
                rx = (nx % n + n) % n;
                ry = (ny % m + m) % m;

                // 入队判断
                if (maze[rx][ry] == '#')
                    continue;
                // 1. 如果这个相对点以前没来过，记录它现在的绝对坐标，入队
                if (!vis[rx][ry].vised)
                {
                    vis[rx][ry].rx = nx;
                    vis[rx][ry].ry = ny;
                    vis[rx][ry].vised = true;
                    q.push({nx, ny}); // 队列里也要存绝对坐标
                }
                // 2. 如果这个相对点以前来过，但绝对坐标和以前不一样！
                else if (vis[rx][ry].rx != nx || vis[rx][ry].ry != ny)
                {
                    // 说明我们绕了一圈，走到了另一块新瓷砖，可以无限循环！
                    flag = true;
                    break;
                }
            }
        }

        if (flag)
        {
            cout << "Yes" << '\n';
        }
        else
        {
            cout << "No" << '\n';
        }
    }

    return 0;
}

/*
#include <bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3f; // 用一个十亿多的极大值做标记

char maze[1505][1505];
// 记录到达相对位置 (x, y) 时的绝对坐标，用 pair 存更清爽
pair<int, int> vis[1505][1505];

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    // 直接在这里处理多组输入
    while (cin >> n >> m)
    {
        int sx = 0, sy = 0;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                cin >> maze[i][j];
                if (maze[i][j] == 'S')
                {
                    sx = i;
                    sy = j;
                }
            }
        }

        // 核心技巧：用 0x3f 填满 vis，表示所有点都“未访问”
        // 这样我们就不再需要额外的 bool vised 了！
        memset(vis, 0x3f, sizeof(vis));

        queue<pair<int, int>> q;
        q.push({sx, sy});
        vis[sx][sy] = {sx, sy};

        bool flag = false;

        while (!q.empty() && !flag)
        {
            // 使用 C++17 的结构化绑定，直接解包坐标
            auto [x, y] = q.front();
            q.pop();

            for (int i = 0; i < 4; i++)
            {
                int nx = x + dx[i];
                int ny = y + dy[i];

                // 算出相对坐标
                int rx = (nx % n + n) % n;
                int ry = (ny % m + m) % m;

                if (maze[rx][ry] == '#') continue;

                // 如果这个点的坐标还是 INF（极大值），说明从没来过
                if (vis[rx][ry].first == INF)
                {
                    vis[rx][ry] = {nx, ny};
                    q.push({nx, ny});
                }
                // 如果来过，且绝对坐标不一样了，说明绕到了新副本！
                else if (vis[rx][ry].first != nx || vis[rx][ry].second != ny)
                {
                    flag = true;
                    break;
                }
            }
        }

        cout << (flag ? "Yes\n" : "No\n");
    }

    return 0;
}*/