/*
 * Dijkstra 单源最短路（非负边权）
 * 包含：
 *   1. 堆优化版 O((n + m) log n)：适用于稀疏图（支持路径还原）
 *   2. 朴素版 O(n^2 + m)：适用于稠密图（如完全图）
 * 关键修复：统一使用 long long 存距离防溢出；彻底解决旧版堆优化受稠密图 N=510 限制越界的问题
 */
#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

/* ===== 1. 堆优化 Dijkstra（稀疏图首选） ===== */
struct Dijkstra {
    int n;
    std::vector<std::vector<std::pair<int, ll>>> g;
    std::vector<ll> dist;
    std::vector<int> pre;  // 记录最短路前驱，用于还原路径

    explicit Dijkstra(int n) : n(n), g(n + 1) {}

    void add_edge(int u, int v, ll w) {
        g[u].push_back({v, w});
    }

    void run(int s) {
        dist.assign(n + 1, INF);
        pre.assign(n + 1, -1);
        std::priority_queue<std::pair<ll, int>, std::vector<std::pair<ll, int>>, std::greater<std::pair<ll, int>>> pq;
        dist[s] = 0;
        pq.push({0, s});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;  // 懒惰删除过期状态
            for (auto [v, w] : g[u]) {
                if (dist[v] > d + w) {
                    dist[v] = d + w;
                    pre[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    std::vector<int> get_path(int t) const {
        if (dist[t] >= INF) return {};
        std::vector<int> path;
        for (int u = t; u != -1; u = pre[u]) path.push_back(u);
        std::reverse(path.begin(), path.end());
        return path;
    }
};

/* ===== 2. 朴素 Dijkstra（稠密图 O(n^2)，邻接矩阵 g[u][v] 初始为 INF） ===== */
std::vector<ll> dijkstra_dense(int n, int s, const std::vector<std::vector<ll>>& g) {
    std::vector<ll> dist(n + 1, INF);
    std::vector<char> vis(n + 1, 0);
    dist[s] = 0;
    for (int iter = 1; iter <= n; iter++) {
        int u = -1;
        for (int i = 1; i <= n; i++) {
            if (!vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] >= INF) break;
        vis[u] = 1;
        for (int v = 1; v <= n; v++) {
            if (g[u][v] < INF) dist[v] = std::min(dist[v], dist[u] + g[u][v]);
        }
    }
    return dist;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;
    Dijkstra dij(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        dij.add_edge(u, v, w);
    }
    dij.run(s);
    for (int i = 1; i <= n; i++) {
        std::cout << (dij.dist[i] >= INF ? -1 : dij.dist[i]) << " \n"[i == n];
    }
    return 0;
}
