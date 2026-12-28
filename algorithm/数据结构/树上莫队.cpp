/*
 * 树上莫队（欧拉括号序 + 树链剖分 LCA）
 * 复杂度：时间 O(n * sqrt(m))，空间 O(n)
 * 关键修复与优化：
 *   1. 用树链剖分求 LCA 替代定长倍增数组（彻底消除深链 2^16 越界 Bug，且内存省 17 倍）
 *   2. 迭代 DFS 求括号序，防止深链递归爆栈
 *   3. 奇偶化排序 + 先扩后缩
 * 例题：SPOJ COT2（查询树上路径 (u, v) 上不同点权种类数）
 */
#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<int> w(n + 1), vals;
    vals.reserve(n);
    for (int i = 1; i <= n; i++) {
        std::cin >> w[i];
        vals.push_back(w[i]);
    }
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    for (int i = 1; i <= n; i++) {
        w[i] = (int)(std::lower_bound(vals.begin(), vals.end(), w[i]) - vals.begin());
    }

    std::vector<std::vector<int>> g(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // 1. 迭代版 DFS 同时求欧拉括号序 (seq, st, ed) 与树剖所需的 fa/dep/sz/son
    std::vector<int> seq(2 * n + 1), st(n + 1), ed(n + 1);
    std::vector<int> fa(n + 1, 0), dep(n + 1, 0), sz(n + 1, 0), son(n + 1, 0), top(n + 1, 0);
    int timer = 0;

    {
        struct Frame { int u, idx; };
        std::vector<Frame> stk;
        stk.reserve(n);
        stk.push_back({1, 0});
        dep[1] = 1;
        seq[++timer] = 1;
        st[1] = timer;

        while (!stk.empty()) {
            auto& fr = stk.back();
            int u = fr.u;
            if (fr.idx < (int)g[u].size()) {
                int v = g[u][fr.idx++];
                if (v == fa[u]) continue;
                fa[v] = u;
                dep[v] = dep[u] + 1;
                seq[++timer] = v;
                st[v] = timer;
                stk.push_back({v, 0});
            } else {
                seq[++timer] = u;
                ed[u] = timer;
                sz[u]++;
                int p = fa[u];
                if (p) {
                    sz[p] += sz[u];
                    if (sz[u] > sz[son[p]]) son[p] = u;
                }
                stk.pop_back();
            }
        }
    }

    // 2. 迭代版树剖求 top（防爆栈）
    {
        std::vector<std::pair<int, int>> stk = {{1, 1}};
        while (!stk.empty()) {
            auto [u, tp] = stk.back();
            stk.pop_back();
            top[u] = tp;
            for (int v : g[u]) {
                if (v == fa[u] || v == son[u]) continue;
                stk.push_back({v, v});
            }
            if (son[u]) stk.push_back({son[u], tp});
        }
    }

    auto lca = [&](int u, int v) {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
            u = fa[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    };

    // 3. 路径转括号序区间：若 st[u] > st[v] 交换之；
    //    若 lca == u 则区间为 [st[u], st[v]]，无需补 lca；
    //    否则区间为 [ed[u], st[v]]，额外补上 lca 本身
    int B = std::max(1, (int)(2 * n / std::max(1.0, std::sqrt((double)m))));
    struct Query {
        int l, r, p, id, blk;
    };
    std::vector<Query> qs(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        if (st[u] > st[v]) std::swap(u, v);
        int p = lca(u, v);
        int ql = (p == u) ? st[u] : ed[u];
        int qr = st[v];
        qs[i] = {ql, qr, (p == u) ? 0 : p, i, (ql - 1) / B};
    }

    std::sort(qs.begin(), qs.end(), [](const Query& x, const Query& y) {
        if (x.blk != y.blk) return x.blk < y.blk;
        return (x.blk & 1) ? (x.r > y.r) : (x.r < y.r);
    });

    std::vector<int> cnt(vals.size(), 0), ans(m, 0);
    std::vector<char> in_path(n + 1, 0);
    int cur = 0;

    auto toggle = [&](int u) {
        in_path[u] ^= 1;
        if (in_path[u]) {
            if (cnt[w[u]]++ == 0) cur++;
        } else {
            if (--cnt[w[u]] == 0) cur--;
        }
    };

    int L = 1, R = 0;
    for (const auto& q : qs) {
        while (L > q.l) toggle(seq[--L]);
        while (R < q.r) toggle(seq[++R]);
        while (L < q.l) toggle(seq[L++]);
        while (R > q.r) toggle(seq[R--]);
        if (q.p) toggle(q.p);
        ans[q.id] = cur;
        if (q.p) toggle(q.p);
    }

    for (int i = 0; i < m; i++) std::cout << ans[i] << '\n';
    return 0;
}
