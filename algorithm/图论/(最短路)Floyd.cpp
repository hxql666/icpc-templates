/*
 * Floyd 全源最短路 + 无向图最小环 + bitset 传递闭包
 * 复杂度：
 *   - 全源最短路 / 无向图最小环：O(n^3)
 *   - bitset 传递闭包：O(n^3 / 64)，n <= 1000 时极快
 */
#include <algorithm>
#include <bitset>
#include <cstddef>
#include <iostream>
#include <vector>

using ll = long long;
const ll INF = (1LL << 58);  // 防止 3 * INF 溢出 long long（用于最小环求和）

/* ===== 1. 标准 Floyd（兼求无向图最小环长度） =====
 * adj 为原始邻接矩阵（无边填 INF，对角线为 0），调用后 dist 变为全源最短路矩阵
 * 返回无向图最小简单环的长度（若无环返回 INF）
 */
ll floyd_and_min_cycle(int n, const std::vector<std::vector<ll>>& adj, std::vector<std::vector<ll>>& dist) {
    dist = adj;
    ll min_cycle = INF;

    for (int k = 1; k <= n; k++) {
        // 必须在用 k 松弛 dist 之前枚举经过最大编号点 k 的环 (i -> ... -> j -> k -> i)
        for (int i = 1; i < k; i++) {
            for (int j = i + 1; j < k; j++) {
                if (dist[i][j] < INF && adj[i][k] < INF && adj[k][j] < INF) {
                    min_cycle = std::min(min_cycle, dist[i][j] + adj[i][k] + adj[k][j]);
                }
            }
        }
        // 标准 Floyd 松弛
        for (int i = 1; i <= n; i++) {
            if (dist[i][k] >= INF) continue;
            for (int j = 1; j <= n; j++) {
                if (dist[k][j] < INF) {
                    dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    return min_cycle;
}

/* ===== 2. bitset 传递闭包 O(n^3 / w) ===== */
template <std::size_t MAXN = 1005>
void transitive_closure(int n, std::vector<std::bitset<MAXN>>& reach) {
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            if (reach[i].test(k)) reach[i] |= reach[k];
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    if (!(std::cin >> n >> m >> q)) return 0;
    std::vector<std::vector<ll>> adj(n + 1, std::vector<ll>(n + 1, INF)), dist;
    for (int i = 1; i <= n; i++) adj[i][i] = 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        adj[u][v] = std::min(adj[u][v], w);  // 有向图；若无向图请同时更新 adj[v][u]
    }

    floyd_and_min_cycle(n, adj, dist);
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        if (dist[u][v] >= INF / 2) std::cout << "impossible\n";
        else std::cout << dist[u][v] << '\n';
    }
    return 0;
}
