/*
 * 最近公共祖先（LCA）：DFS 序 ST 表 O(1) 查询 + 倍增 LCA（支持 k 级祖先与路径边权最值）
 * 选型建议：
 *   - 只需查询 LCA / 树上距离 / 建虚树：优先用 DFSOrderLCA（预处理 O(n log n)，查询 O(1)，空间为欧拉序一半）
 *   - 需要查询 k 级祖先或路径最大/最小边权：使用 BinaryLiftingLCA（预处理 O(n log n)，查询 O(log n)）
 */
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;

/* ===== 方案 1：DFS 序 RMQ（ST 表）求 LCA，O(n log n) 预处理，O(1) 查询 ===== */
struct DFSOrderLCA {
    int n, timer = 0, LOG = 0;
    std::vector<std::vector<std::pair<int, ll>>> g;
    std::vector<int> dfn, dep;
    std::vector<ll> dist;
    std::vector<std::vector<int>> st;  // st[k][i]: dfn 区间 [i, i + 2^k - 1] 内父亲 dfn 最小的节点

    explicit DFSOrderLCA(int n) : n(n), g(n + 1), dfn(n + 1), dep(n + 1), dist(n + 1) {}

    void add_edge(int u, int v, ll w = 1) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    int higher(int u, int v) const { return dfn[u] < dfn[v] ? u : v; }

    void dfs(int u, int fa) {
        dfn[u] = ++timer;
        st[0][timer] = fa;
        for (auto [v, w] : g[u]) {
            if (v == fa) continue;
            dep[v] = dep[u] + 1;
            dist[v] = dist[u] + w;
            dfs(v, u);
        }
    }

    void build(int root = 1) {
        LOG = std::__lg(std::max(1, n)) + 1;
        st.assign(LOG, std::vector<int>(n + 1, 0));
        timer = 0;
        dep[root] = 0;
        dist[root] = 0;
        dfs(root, 0);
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
        l++;  // 查询 [dfn[u] + 1, dfn[v]] 内所有点父亲中 dfn 最小者
        int k = std::__lg(r - l + 1);
        return higher(st[k][l], st[k][r - (1 << k) + 1]);
    }

    ll distance(int u, int v) const {
        int p = lca(u, v);
        return dist[u] + dist[v] - 2 * dist[p];
    }
};

/* ===== 方案 2：倍增 LCA（支持 k 级祖先与路径最大边权查询） ===== */
struct BinaryLiftingLCA {
    int n, LOG = 0;
    std::vector<std::vector<std::pair<int, ll>>> g;
    std::vector<int> dep;
    std::vector<ll> dist;
    std::vector<std::vector<int>> up;
    std::vector<std::vector<ll>> mx_edge;

    explicit BinaryLiftingLCA(int n) : n(n), g(n + 1), dep(n + 1), dist(n + 1) {}

    void add_edge(int u, int v, ll w = 1) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    void dfs(int u, int fa, ll fw) {
        up[0][u] = fa;
        mx_edge[0][u] = fw;
        for (int k = 1; k < LOG; k++) {
            int mid = up[k - 1][u];
            up[k][u] = up[k - 1][mid];
            mx_edge[k][u] = std::max(mx_edge[k - 1][u], mx_edge[k - 1][mid]);
        }
        for (auto [v, w] : g[u]) {
            if (v == fa) continue;
            dep[v] = dep[u] + 1;
            dist[v] = dist[u] + w;
            dfs(v, u, w);
        }
    }

    void build(int root = 1) {
        LOG = std::__lg(std::max(1, n)) + 1;
        up.assign(LOG, std::vector<int>(n + 1, 0));
        mx_edge.assign(LOG, std::vector<ll>(n + 1, -(1LL << 60)));
        dep[root] = 0;
        dist[root] = 0;
        dfs(root, 0, -(1LL << 60));
    }

    int kth_ancestor(int u, int k) const {
        if (k > dep[u]) return 0;
        for (int i = 0; i < LOG && u; i++) {
            if (k >> i & 1) u = up[i][u];
        }
        return u;
    }

    int lca(int u, int v) const {
        if (dep[u] < dep[v]) std::swap(u, v);
        u = kth_ancestor(u, dep[u] - dep[v]);
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }
        return up[0][u];
    }

    // 查询 u 到 v 路径上的最大边权（u == v 时返回 -INF）
    ll path_max_edge(int u, int v) const {
        ll ans = -(1LL << 60);
        if (dep[u] < dep[v]) std::swap(u, v);
        int diff = dep[u] - dep[v];
        for (int k = 0; k < LOG; k++) {
            if (diff >> k & 1) {
                ans = std::max(ans, mx_edge[k][u]);
                u = up[k][u];
            }
        }
        if (u == v) return ans;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                ans = std::max({ans, mx_edge[k][u], mx_edge[k][v]});
                u = up[k][u];
                v = up[k][v];
            }
        }
        return std::max({ans, mx_edge[0][u], mx_edge[0][v]});
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, root;
    if (!(std::cin >> n >> m >> root)) return 0;
    DFSOrderLCA solver(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        std::cin >> u >> v;
        solver.add_edge(u, v);
    }
    solver.build(root);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        std::cout << solver.lca(u, v) << '\n';
    }
    return 0;
}
