/*
 * 二分图最大匹配（匈牙利算法，时间戳优化免 memset）
 * 复杂度：最坏 O(n1 * m)，一般稀疏图极快
 * 选型提示：若点数 n > 2000 或边数 m > 1e5，直接改用 Dinic 网络流求最大匹配（O(m * sqrt(n))）！
 *
 * 二分图必背四大定理（Kőnig / Dilworth）：
 *   1. 最小点覆盖 = 最大匹配
 *   2. 最大独立集 = 总顶点数 - 最大匹配
 *   3. 最小边覆盖（无孤立点）= 总顶点数 - 最大匹配
 *   4. DAG 最小不相交路径覆盖 = 顶点数 - 拆点二分图最大匹配
 *      DAG 最小可相交路径覆盖 = 先跑传递闭包，再求拆点二分图最大匹配
 */
#include <iostream>
#include <vector>

struct Hungarian {
    int n1, n2;
    std::vector<std::vector<int>> g;  // 左部 1..n1 连向右部 1..n2
    std::vector<int> match_r;    // match_r[v]: 右部点 v 匹配的左部点，0 表示未匹配
    std::vector<int> vis;        // 时间戳数组，省去每轮 memset
    int timer = 0;

    Hungarian(int n1, int n2) : n1(n1), n2(n2), g(n1 + 1), match_r(n2 + 1, 0), vis(n2 + 1, 0) {}

    void add_edge(int u, int v) { g[u].push_back(v); }

    bool dfs(int u) {
        for (int v : g[u]) {
            if (vis[v] == timer) continue;
            vis[v] = timer;
            if (!match_r[v] || dfs(match_r[v])) {
                match_r[v] = u;
                return true;
            }
        }
        return false;
    }

    int max_matching() {
        int ans = 0;
        for (int i = 1; i <= n1; i++) {
            timer++;
            if (dfs(i)) ans++;
        }
        return ans;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n1, n2, m;
    if (!(std::cin >> n1 >> n2 >> m)) return 0;
    Hungarian h(n1, n2);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        h.add_edge(u, v);
    }
    std::cout << h.max_matching() << '\n';
    return 0;
}
