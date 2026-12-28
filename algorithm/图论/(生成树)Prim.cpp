/*
 * Prim 最小生成树（稠密图 / 完全图首选）
 * 复杂度：O(n^2)（无需存边，适合边权可 O(1) 计算的平面完全图，如欧氏距离 MST）
 */
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

// g 为 1-indexed 邻接矩阵，无边填 INF；返回 {是否连通, MST 总权值}
std::pair<bool, ll> prim_dense(int n, const std::vector<std::vector<ll>>& g) {
    std::vector<ll> dist(n + 1, INF);
    std::vector<char> vis(n + 1, 0);
    ll total = 0;

    for (int iter = 0; iter < n; iter++) {
        int u = -1;
        for (int i = 1; i <= n; i++) {
            if (!vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (iter > 0 && (u == -1 || dist[u] >= INF)) return {false, 0};
        if (iter > 0) total += dist[u];
        vis[u] = 1;
        for (int v = 1; v <= n; v++) {
            if (!vis[v]) dist[v] = std::min(dist[v], g[u][v]);
        }
    }
    return {true, total};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::vector<ll>> g(n + 1, std::vector<ll>(n + 1, INF));
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        g[u][v] = g[v][u] = std::min(g[u][v], w);
    }
    auto [ok, ans] = prim_dense(n, g);
    if (!ok) std::cout << "impossible\n";
    else std::cout << ans << '\n';
    return 0;
}
