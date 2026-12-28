/*
 * 树形 DP 与换根 DP（三大核心模型）
 *   1. 子树 DP（最大权独立集）：O(n)
 *   2. 树上背包（上下界优化）：严格 O(n * m)（绝不可写成朴素 O(n * m^2)）
 *   3. 换根 DP（二次扫描）：O(n) 求以每个点为根的全局统计量（如到所有点的距离和）
 */
#include <algorithm>
#include <array>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;

/* ===== 模型 1：树上最大权独立集 ===== */
ll max_independent_set(int n, const std::vector<std::vector<int>>& g, const std::vector<ll>& w) {
    std::vector<std::array<ll, 2>> f(n + 1, {0, 0});
    auto dfs = [&](auto&& self, int u, int fa) -> void {
        f[u][0] = 0;
        f[u][1] = w[u];
        for (int v : g[u]) {
            if (v == fa) continue;
            self(self, v, u);
            f[u][0] += std::max(f[v][0], f[v][1]);
            f[u][1] += f[v][0];
        }
    };
    dfs(dfs, 1, 0);
    return std::max(f[1][0], f[1][1]);
}

/* ===== 模型 2：树上背包（上下界优化 O(n * m)） =====
 * 题意：每选一个节点必须选其父节点（有根树依赖背包），总共选恰好 m 个节点的最大权值和
 */
ll tree_knapsack(int n, int m, int root, const std::vector<std::vector<int>>& g, const std::vector<ll>& val) {
    const ll NEG = -(1LL << 60);
    std::vector<std::vector<ll>> f(n + 1, std::vector<ll>(m + 1, NEG));
    std::vector<int> sz(n + 1, 0);

    auto dfs = [&](auto&& self, int u, int fa) -> void {
        sz[u] = 1;
        f[u][1] = val[u];
        for (int v : g[u]) {
            if (v == fa) continue;
            self(self, v, u);
            // 关键上下界优化：每对节点只在 LCA 处合并一次，总复杂度严格 O(n * m)
            int lim_u = std::min(sz[u], m);
            int lim_v = std::min(sz[v], m);
            std::vector<ll> nf = f[u];
            for (int i = 1; i <= lim_u; i++) {
                if (f[u][i] <= NEG / 2) continue;
                for (int j = 1; j <= lim_v && i + j <= m; j++) {
                    if (f[v][j] <= NEG / 2) continue;
                    nf[i + j] = std::max(nf[i + j], f[u][i] + f[v][j]);
                }
            }
            f[u].swap(nf);
            sz[u] += sz[v];
        }
    };
    dfs(dfs, root, 0);
    return f[root][m];
}

/* ===== 模型 3：换根 DP（求每个点到其他所有节点的带权距离和） ===== */
std::vector<ll> reroot_dist_sum(int n, const std::vector<std::vector<std::pair<int, ll>>>& g) {
    std::vector<int> sz(n + 1, 0);
    std::vector<ll> down(n + 1, 0), ans(n + 1, 0);

    // 第一次 DFS：以 1 为根，计算 sz[u] 和子树内到 u 的距离和 down[u]
    auto dfs1 = [&](auto&& self, int u, int fa) -> void {
        sz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa) continue;
            self(self, v, u);
            sz[u] += sz[v];
            down[u] += down[v] + w * sz[v];
        }
    };

    // 第二次 DFS：根从 u 换到子节点 v，v 子树内 sz[v] 个点距离 -w，其余 (n - sz[v]) 个点距离 +w
    auto dfs2 = [&](auto&& self, int u, int fa) -> void {
        for (auto [v, w] : g[u]) {
            if (v == fa) continue;
            ans[v] = ans[u] + w * (n - 2LL * sz[v]);
            self(self, v, u);
        }
    };

    dfs1(dfs1, 1, 0);
    ans[1] = down[1];
    dfs2(dfs2, 1, 0);
    return ans;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::vector<std::pair<int, ll>>> g(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    auto ans = reroot_dist_sum(n, g);
    for (int i = 1; i <= n; i++) std::cout << ans[i] << " \n"[i == n];
    return 0;
}
