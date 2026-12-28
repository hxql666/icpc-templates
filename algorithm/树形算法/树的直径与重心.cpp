/*
 * 树的直径与树的重心
 * 复杂度：时间 O(n)，空间 O(n)
 * 要点：
 *   1. 两次 DFS 求直径：仅适用于非负边权，可直接还原直径的两个端点与整条路径
 *   2. 树形 DP 求直径：适用于任意边权（含负边权）
 *   3. 树的重心：删去后最大连通块 <= n / 2；一棵树至多有 2 个重心，且若有 2 个则必相邻
 */
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;

struct TreeBasic {
    int n;
    std::vector<std::vector<std::pair<int, ll>>> g;

    explicit TreeBasic(int n) : n(n), g(n + 1) {}

    void add_edge(int u, int v, ll w = 1) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    // 1. 两次 DFS 求非负权树直径，返回 {直径长度, 直径路径上的点序}
    std::pair<ll, std::vector<int>> diameter_nonneg() const {
        std::vector<ll> dist(n + 1, 0);
        std::vector<int> fa(n + 1, 0);

        auto dfs = [&](auto&& self, int u, int p, int& far) -> void {
            fa[u] = p;
            if (dist[u] > dist[far]) far = u;
            for (auto [v, w] : g[u]) {
                if (v == p) continue;
                dist[v] = dist[u] + w;
                self(self, v, u, far);
            }
        };

        int u = 1;
        dist[1] = 0;
        dfs(dfs, 1, 0, u);

        int v = u;
        dist[u] = 0;
        dfs(dfs, u, 0, v);

        std::vector<int> path;
        for (int x = v; x != 0; x = fa[x]) path.push_back(x);
        std::reverse(path.begin(), path.end());
        return {dist[v], path};
    }

    // 2. 树形 DP 求任意边权（支持负权）树的直径长度
    ll diameter_any_weight() const {
        ll ans = 0;
        auto dfs = [&](auto&& self, int u, int p) -> ll {
            ll d1 = 0, d2 = 0;  // 向下最长、次长链（允许停在 u，初值为 0）
            for (auto [v, w] : g[u]) {
                if (v == p) continue;
                ll d = self(self, v, u) + w;
                if (d > d1) d2 = d1, d1 = d;
                else if (d > d2) d2 = d;
            }
            ans = std::max(ans, d1 + d2);
            return d1;
        };
        dfs(dfs, 1, 0);
        return ans;
    }

    // 3. 求树的重心（返回 1 或 2 个重心编号）
    std::vector<int> centroids() const {
        std::vector<int> sz(n + 1, 0), res;
        int best = n;
        auto dfs = [&](auto&& self, int u, int p) -> void {
            sz[u] = 1;
            int mx = 0;
            for (auto [v, w] : g[u]) {
                if (v == p) continue;
                self(self, v, u);
                sz[u] += sz[v];
                mx = std::max(mx, sz[v]);
            }
            mx = std::max(mx, n - sz[u]);
            if (mx < best) {
                best = mx;
                res = {u};
            } else if (mx == best) {
                res.push_back(u);
            }
        };
        dfs(dfs, 1, 0);
        return res;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    TreeBasic tr(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        tr.add_edge(u, v, w);
    }
    auto [diam, path] = tr.diameter_nonneg();
    auto cen = tr.centroids();
    std::cout << diam << '\n';
    for (int c : cen) std::cout << c << ' ';
    std::cout << '\n';
    return 0;
}
