/*
 * Bellman-Ford 算法（带边数限制的负权最短路）
 * 复杂度：O(k * m)（k 为最多允许经过的边数）
 * 关键修复：
 *   1. 使用 backup 防止同一轮松弛串联
 *   2. 仅当 backup[u] < INF 时才松弛，防止不可达点经负权边产生虚假松弛
 */
#include <iostream>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

struct Edge {
    int u, v;
    ll w;
};

// 从 s 出发，经过至多 k 条边到达各点的最短路
std::vector<ll> bellman_ford_k(int n, int s, int k, const std::vector<Edge>& edges) {
    std::vector<ll> dist(n + 1, INF), backup;
    dist[s] = 0;

    for (int iter = 0; iter < k; iter++) {
        backup = dist;
        bool updated = false;
        for (const auto& e : edges) {
            if (backup[e.u] < INF && dist[e.v] > backup[e.u] + e.w) {
                dist[e.v] = backup[e.u] + e.w;
                updated = true;
            }
        }
        if (!updated) break;
    }
    return dist;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k;
    if (!(std::cin >> n >> m >> k)) return 0;
    std::vector<Edge> edges(m);
    for (int i = 0; i < m; i++) std::cin >> edges[i].u >> edges[i].v >> edges[i].w;

    auto dist = bellman_ford_k(n, 1, k, edges);
    if (dist[n] >= INF / 2) std::cout << "impossible\n";
    else std::cout << dist[n] << '\n';
    return 0;
}
