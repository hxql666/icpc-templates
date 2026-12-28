/*
 * 树上差分（点差分 & 边差分）
 * 复杂度：预处理 O(n log n)，单次路径修改 O(1)，最终一遍 DFS 还原 O(n)
 * 要点：
 *   - 点差分（路径 u..v 上所有点 +w）：
 *       diff[u] += w, diff[v] += w, diff[lca] -= w, diff[fa[lca]] -= w
 *   - 边差分（路径 u..v 上所有边 +w，边权下放到较深端点）：
 *       diff[u] += w, diff[v] += w, diff[lca] -= 2 * w
 */
#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

struct TreeDiff {
    int n, timer = 0, LOG = 0;
    std::vector<std::vector<int>> g;
    std::vector<int> dfn, fa;
    std::vector<std::vector<int>> st;
    std::vector<ll> diff;

    explicit TreeDiff(int n) : n(n), g(n + 1), dfn(n + 1), fa(n + 1), diff(n + 1, 0) {}

    void add_edge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int higher(int u, int v) const { return dfn[u] < dfn[v] ? u : v; }

    void dfs_init(int u, int p) {
        fa[u] = p;
        dfn[u] = ++timer;
        st[0][timer] = p;
        for (int v : g[u]) {
            if (v == p) continue;
            dfs_init(v, u);
        }
    }

    void build(int root = 1) {
        LOG = std::__lg(std::max(1, n)) + 1;
        st.assign(LOG, std::vector<int>(n + 1, 0));
        timer = 0;
        dfs_init(root, 0);
        for (int k = 1; k < LOG; k++) {
            for (int i = 1; i + (1 << k) - 1 <= n; i++) {
                st[k][i] = higher(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    int lca(int u, int v) const {
        if (u == v) return u;
        int l = dfn[u], r = dfn[v];
        if (l > r) std::swap(l, r);
        l++;
        int k = std::__lg(r - l + 1);
        return higher(st[k][l], st[k][r - (1 << k) + 1]);
    }

    // 点差分：路径 u-v 上每个点加 w
    void add_node_path(int u, int v, ll w) {
        int p = lca(u, v);
        diff[u] += w;
        diff[v] += w;
        diff[p] -= w;
        if (fa[p]) diff[fa[p]] -= w;
    }

    // 边差分：路径 u-v 上每条边加 w（还原后 diff[x] 表示边 (x, fa[x]) 的权值）
    void add_edge_path(int u, int v, ll w) {
        int p = lca(u, v);
        diff[u] += w;
        diff[v] += w;
        diff[p] -= 2 * w;
    }

    // 一遍子树和还原所有点/边最终权值
    void push_up(int root = 1) {
        auto dfs = [&](auto&& self, int u, int p) -> void {
            for (int v : g[u]) {
                if (v == p) continue;
                self(self, v, u);
                diff[u] += diff[v];
            }
        };
        dfs(dfs, root, 0);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    TreeDiff td(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        std::cin >> u >> v;
        td.add_edge(u, v);
    }
    td.build(1);
    while (m--) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        td.add_node_path(u, v, w);
    }
    td.push_up(1);
    ll ans = 0;
    for (int i = 1; i <= n; i++) ans = std::max(ans, td.diff[i]);
    std::cout << ans << '\n';
    return 0;
}
