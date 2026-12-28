/*
 * 树链剖分（Heavy-Light Decomposition, HLD）
 * 复杂度：
 *   - 预处理：O(n)
 *   - 树剖 LCA：O(log n)，常数极小
 *   - 路径修改/查询：O(log^2 n)
 *   - 子树修改/查询：O(log n)
 * 边权转点权提示：
 *   将每条边的权值下放到深度更大的端点上；路径操作最后一段 dep[u] <= dep[v] 时，
 *   若 u != v，则改查区间 [dfn[u] + 1, dfn[v]]（跳过 LCA 本身）。
 */
#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

struct HLD {
    int n, timer = 0;
    ll mod;
    std::vector<std::vector<int>> g;
    std::vector<int> fa, dep, sz, son, top, dfn, rk;
    std::vector<ll> w, sum, lazy;

    HLD(int n, ll mod)
        : n(n), mod(mod), g(n + 1), fa(n + 1), dep(n + 1), sz(n + 1),
          son(n + 1), top(n + 1), dfn(n + 1), rk(n + 1),
          w(n + 1), sum(4 * n + 5), lazy(4 * n + 5) {}

    void add_edge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void dfs1(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        sz[u] = 1;
        son[u] = 0;
        for (int v : g[u]) {
            if (v == f) continue;
            dfs1(v, u);
            sz[u] += sz[v];
            if (sz[v] > sz[son[u]]) son[u] = v;
        }
    }

    void dfs2(int u, int tp) {
        top[u] = tp;
        dfn[u] = ++timer;
        rk[timer] = u;
        if (son[u]) dfs2(son[u], tp);
        for (int v : g[u]) {
            if (v == fa[u] || v == son[u]) continue;
            dfs2(v, v);
        }
    }

    /* ===== 内置取模线段树 ===== */
    inline void apply(int u, int len, ll v) {
        v %= mod;
        sum[u] = (sum[u] + v * len) % mod;
        lazy[u] = (lazy[u] + v) % mod;
    }

    void pushdown(int u, int l, int r) {
        if (!lazy[u]) return;
        int mid = (l + r) >> 1;
        apply(u << 1, mid - l + 1, lazy[u]);
        apply(u << 1 | 1, r - mid, lazy[u]);
        lazy[u] = 0;
    }

    void seg_build(int u, int l, int r) {
        lazy[u] = 0;
        if (l == r) {
            sum[u] = (w[rk[l]] % mod + mod) % mod;
            return;
        }
        int mid = (l + r) >> 1;
        seg_build(u << 1, l, mid);
        seg_build(u << 1 | 1, mid + 1, r);
        sum[u] = (sum[u << 1] + sum[u << 1 | 1]) % mod;
    }

    void seg_add(int u, int l, int r, int ql, int qr, ll v) {
        if (ql <= l && r <= qr) { apply(u, r - l + 1, v); return; }
        pushdown(u, l, r);
        int mid = (l + r) >> 1;
        if (ql <= mid) seg_add(u << 1, l, mid, ql, qr, v);
        if (qr > mid) seg_add(u << 1 | 1, mid + 1, r, ql, qr, v);
        sum[u] = (sum[u << 1] + sum[u << 1 | 1]) % mod;
    }

    ll seg_query(int u, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return sum[u];
        pushdown(u, l, r);
        int mid = (l + r) >> 1;
        ll res = 0;
        if (ql <= mid) res += seg_query(u << 1, l, mid, ql, qr);
        if (qr > mid) res += seg_query(u << 1 | 1, mid + 1, r, ql, qr);
        return res % mod;
    }

    void build(int root) {
        timer = 0;
        dfs1(root, 0);
        dfs2(root, root);
        seg_build(1, 1, n);
    }

    int lca(int u, int v) const {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
            u = fa[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }

    void path_add(int u, int v, ll val) {
        val = (val % mod + mod) % mod;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
            seg_add(1, 1, n, dfn[top[u]], dfn[u], val);
            u = fa[top[u]];
        }
        if (dep[u] > dep[v]) std::swap(u, v);
        seg_add(1, 1, n, dfn[u], dfn[v], val);
    }

    ll path_sum(int u, int v) {
        ll res = 0;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
            res = (res + seg_query(1, 1, n, dfn[top[u]], dfn[u])) % mod;
            u = fa[top[u]];
        }
        if (dep[u] > dep[v]) std::swap(u, v);
        res = (res + seg_query(1, 1, n, dfn[u], dfn[v])) % mod;
        return res;
    }

    void subtree_add(int u, ll val) {
        val = (val % mod + mod) % mod;
        seg_add(1, 1, n, dfn[u], dfn[u] + sz[u] - 1, val);
    }

    ll subtree_sum(int u) {
        return seg_query(1, 1, n, dfn[u], dfn[u] + sz[u] - 1);
    }
};

// 例题：洛谷 P3384 轻重链剖分
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, root;
    ll mod;
    if (!(std::cin >> n >> m >> root >> mod)) return 0;
    HLD hld(n, mod);
    for (int i = 1; i <= n; i++) std::cin >> hld.w[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        std::cin >> u >> v;
        hld.add_edge(u, v);
    }
    hld.build(root);

    while (m--) {
        int op;
        std::cin >> op;
        if (op == 1) { int u, v; ll z; std::cin >> u >> v >> z; hld.path_add(u, v, z); }
        else if (op == 2) { int u, v; std::cin >> u >> v; std::cout << hld.path_sum(u, v) << '\n'; }
        else if (op == 3) { int u; ll z; std::cin >> u >> z; hld.subtree_add(u, z); }
        else { int u; std::cin >> u; std::cout << hld.subtree_sum(u) << '\n'; }
    }
    return 0;
}
