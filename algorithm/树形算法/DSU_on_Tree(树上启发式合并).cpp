/*
 * DSU on Tree（树上启发式合并，DFS 序线性扫描优化版）
 * 复杂度：时间 O(n log n)，空间 O(n)
 * 优化点：预处理 DFS 序 [tin[u], tout[u]]，添加/清空轻子树时直接线性遍历 id[l..r]，
 *         彻底免去二次递归，常数更小、不易写错。
 * 例题：CF 600E Lomsat gelral（求每个子树中出现次数最多的颜色编号之和）
 */
#include <iostream>
#include <vector>

using ll = long long;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> col(n + 1);
    for (int i = 1; i <= n; i++) std::cin >> col[i];

    std::vector<std::vector<int>> g(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    std::vector<int> sz(n + 1), son(n + 1), tin(n + 1), tout(n + 1), ord(n + 1);
    int timer = 0;

    auto dfs1 = [&](auto&& self, int u, int fa) -> void {
        sz[u] = 1;
        tin[u] = ++timer;
        ord[timer] = u;
        for (int v : g[u]) {
            if (v == fa) continue;
            self(self, v, u);
            sz[u] += sz[v];
            if (sz[v] > sz[son[u]]) son[u] = v;
        }
        tout[u] = timer;
    };

    std::vector<int> cnt(n + 1, 0);
    std::vector<ll> ans(n + 1, 0);
    int mx = 0;
    ll cur_sum = 0;

    auto add_node = [&](int u) {
        int c = col[u];
        cnt[c]++;
        if (cnt[c] > mx) {
            mx = cnt[c];
            cur_sum = c;
        } else if (cnt[c] == mx) {
            cur_sum += c;
        }
    };

    auto dfs2 = [&](auto&& self, int u, int fa, bool keep) -> void {
        // 1. 先处理所有轻儿子并清空
        for (int v : g[u]) {
            if (v == fa || v == son[u]) continue;
            self(self, v, u, false);
        }
        // 2. 处理重儿子并保留其全局统计
        if (son[u]) self(self, son[u], u, true);

        // 3. 线性加入所有轻子树 + 当前节点自身
        for (int v : g[u]) {
            if (v == fa || v == son[u]) continue;
            for (int t = tin[v]; t <= tout[v]; t++) add_node(ord[t]);
        }
        add_node(u);
        ans[u] = cur_sum;

        // 4. 若不保留，线性清空整个 u 子树
        if (!keep) {
            for (int t = tin[u]; t <= tout[u]; t++) cnt[col[ord[t]]]--;
            mx = 0;
            cur_sum = 0;
        }
    };

    dfs1(dfs1, 1, 0);
    dfs2(dfs2, 1, 0, true);

    for (int i = 1; i <= n; i++) std::cout << ans[i] << " \n"[i == n];
    return 0;
}
