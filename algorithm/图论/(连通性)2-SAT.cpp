/*
 * 2-SAT 问题（基于 Tarjan 强连通分量）
 * 复杂度：时间 O(n + m)，空间 O(n + m)
 * 编码约定（0-indexed，n 个布尔变量 x_0 .. x_{n-1}）：
 *   - 2 * i     表示 x_i == false (0)
 *   - 2 * i + 1 表示 x_i == true  (1)
 * 建边规则：
 *   - (x_u == a) OR (x_v == b)：若 x_u != a 则必有 x_v == b；若 x_v != b 则必有 x_u == a
 *   - 强制 x_u == a：等价于 (x_u == a) OR (x_u == a)，即连边 (x_u != a) -> (x_u == a)
 * 构造解规则：
 *   Tarjan 得到的 SCC 编号是「逆拓扑序」（编号越小越靠后）；
 *   因此若 scc[2*i + 1] < scc[2*i]，取 x_i = true，否则取 x_i = false。
 */
#include <algorithm>
#include <iostream>
#include <vector>

struct TwoSAT {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> ans;  // 解向量（0 或 1，0-indexed）

    explicit TwoSAT(int n) : n(n), g(2 * n), ans(n, 0) {}

    // 添加子句：(x_u == a) OR (x_v == b)
    void add_or(int u, bool a, int v, bool b) {
        g[2 * u + (!a)].push_back(2 * v + b);
        g[2 * v + (!b)].push_back(2 * u + a);
    }

    // 强制 x_u == a
    void set_val(int u, bool a) {
        g[2 * u + (!a)].push_back(2 * u + a);
    }

    // 约束 x_u == x_v
    void add_equal(int u, int v) {
        add_or(u, false, v, true);
        add_or(u, true, v, false);
    }

    // 约束 x_u != x_v
    void add_not_equal(int u, int v) {
        add_or(u, false, v, false);
        add_or(u, true, v, true);
    }

    // 求解 2-SAT；返回是否有解，有解时结果存于 ans[0..n-1]
    bool solve() {
        int V = 2 * n, timer = 0, scc_cnt = 0;
        std::vector<int> dfn(V, 0), low(V, 0), scc(V, 0), stk;
        std::vector<char> in_stk(V, 0);

        auto dfs = [&](auto&& self, int u) -> void {
            dfn[u] = low[u] = ++timer;
            stk.push_back(u);
            in_stk[u] = 1;
            for (int v : g[u]) {
                if (!dfn[v]) {
                    self(self, v);
                    low[u] = std::min(low[u], low[v]);
                } else if (in_stk[v]) {
                    low[u] = std::min(low[u], dfn[v]);
                }
            }
            if (dfn[u] == low[u]) {
                scc_cnt++;
                while (true) {
                    int v = stk.back();
                    stk.pop_back();
                    in_stk[v] = 0;
                    scc[v] = scc_cnt;
                    if (v == u) break;
                }
            }
        };

        for (int i = 0; i < V; i++) {
            if (!dfn[i]) dfs(dfs, i);
        }
        for (int i = 0; i < n; i++) {
            if (scc[2 * i] == scc[2 * i + 1]) return false;
            ans[i] = (scc[2 * i + 1] < scc[2 * i]) ? 1 : 0;
        }
        return true;
    }
};

// 例题：洛谷 P4782 【模板】2-SAT
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    TwoSAT sat(n);
    while (m--) {
        int i, a, j, b;
        std::cin >> i >> a >> j >> b;
        sat.add_or(i - 1, a != 0, j - 1, b != 0);
    }
    if (!sat.solve()) {
        std::cout << "IMPOSSIBLE\n";
    } else {
        std::cout << "POSSIBLE\n";
        for (int i = 0; i < n; i++) std::cout << sat.ans[i] << " \n"[i + 1 == n];
    }
    return 0;
}
