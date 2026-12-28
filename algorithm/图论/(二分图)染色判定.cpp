/*
 * 二分图染色判定（BFS / DFS）
 * 复杂度：O(n + m)
 * 性质：无向图是二分图 <=> 图中不含奇数长度的环
 * 说明：color[u] = 0 表示未染色，1 和 2 表示两种颜色（反色为 3 - c）
 */
#include <iostream>
#include <queue>
#include <vector>

// 返回是否为二分图；若是，color[1..n] 中为 1 或 2 的合法二染色方案
bool is_bipartite(int n, const std::vector<std::vector<int>>& g, std::vector<int>& color) {
    color.assign(n + 1, 0);
    std::queue<int> q;
    for (int s = 1; s <= n; s++) {
        if (color[s]) continue;
        color[s] = 1;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                if (!color[v]) {
                    color[v] = 3 - color[u];
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::vector<int>> g(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::vector<int> color;
    std::cout << (is_bipartite(n, g, color) ? "Yes\n" : "No\n");
    return 0;
}
