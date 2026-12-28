/*
 * Tarjan 连通性全家桶：
 *   1. 有向图强连通分量（SCC）与缩点 DAG
 *   2. 无向图割点（Articulation Points）与点双连通分量（v-DCC）
 *   3. 无向图割边（Bridge）与边双连通分量（e-DCC）
 * 复杂度：全部严格 O(n + m)
 * 关键修复：无向图桥/边双使用显式边编号 eid（成对为 2k, 2k+1，^1 即反向边），
 *           彻底修复旧版 tot 从 0 开始 ++tot 导致 faEdge ^ 1 错位的致命 Bug！
 */
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

/* ===== 1. 有向图 SCC 缩点 ===== */
struct TarjanSCC {
    int n, timer = 0, scc_cnt = 0;
    std::vector<std::vector<int>> g;
    std::vector<int> dfn, low, scc, stk;
    std::vector<char> in_stk;

    explicit TarjanSCC(int n)
        : n(n), g(n + 1), dfn(n + 1, 0), low(n + 1, 0), scc(n + 1, 0), in_stk(n + 1, 0) {}

    void add_edge(int u, int v) { g[u].push_back(v); }

    void dfs(int u) {
        dfn[u] = low[u] = ++timer;
        stk.push_back(u);
        in_stk[u] = 1;
        for (int v : g[u]) {
            if (!dfn[v]) {
                dfs(v);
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
    }

    // 运行后 scc[1..n] 编号范围为 1..scc_cnt，且天然满足「逆拓扑序」（编号越小越靠近汇点）
    void run() {
        for (int i = 1; i <= n; i++) {
            if (!dfn[i]) dfs(i);
        }
    }

    // 构建去重后的缩点 DAG（节点 1..scc_cnt）
    std::vector<std::vector<int>> build_dag() const {
        std::vector<std::vector<int>> dag(scc_cnt + 1);
        for (int u = 1; u <= n; u++) {
            for (int v : g[u]) {
                if (scc[u] != scc[v]) dag[scc[u]].push_back(scc[v]);
            }
        }
        for (int i = 1; i <= scc_cnt; i++) {
            std::sort(dag[i].begin(), dag[i].end());
            dag[i].erase(std::unique(dag[i].begin(), dag[i].end()), dag[i].end());
        }
        return dag;
    }
};

/* ===== 2. 无向图割边（桥）与边双连通分量（e-DCC） ===== */
struct TarjanEDCC {
    int n, timer = 0, edcc_cnt = 0;
    std::vector<std::vector<std::pair<int, int>>> g;  // (邻居 v, 半边编号 eid)，正向 2k 反向 2k+1
    std::vector<int> dfn, low, edcc, stk;
    std::vector<char> is_bridge;            // is_bridge[edge_idx] 标记第 edge_idx 条无向边是否为桥
    int edge_cnt = 0;

    explicit TarjanEDCC(int n)
        : n(n), g(n + 1), dfn(n + 1, 0), low(n + 1, 0), edcc(n + 1, 0) {}

    // 添加第 edge_cnt 条无向边（0-indexed），返回其无向边编号
    int add_edge(int u, int v) {
        int id = edge_cnt++;
        g[u].push_back({v, id << 1});
        g[v].push_back({u, id << 1 | 1});
        is_bridge.push_back(0);
        return id;
    }

    void dfs(int u, int in_eid) {
        dfn[u] = low[u] = ++timer;
        stk.push_back(u);
        for (auto [v, eid] : g[u]) {
            if (eid == (in_eid ^ 1)) continue;  // 精准跳过刚走来的反向半边（天然支持重边！）
            if (!dfn[v]) {
                dfs(v, eid);
                low[u] = std::min(low[u], low[v]);
                if (low[v] > dfn[u]) is_bridge[eid >> 1] = 1;
            } else {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            edcc_cnt++;
            while (true) {
                int v = stk.back();
                stk.pop_back();
                edcc[v] = edcc_cnt;
                if (v == u) break;
            }
        }
    }

    void run() {
        for (int i = 1; i <= n; i++) {
            if (!dfn[i]) dfs(i, -2);  // -2 ^ 1 = -1，不会匹配任何合法半边编号 (>=0)
        }
    }
};

/* ===== 3. 无向图割点与点双连通分量（v-DCC） ===== */
struct TarjanVDCC {
    int n, timer = 0;
    std::vector<std::vector<int>> g, vdcc;
    std::vector<int> dfn, low, stk;
    std::vector<char> is_cut;

    explicit TarjanVDCC(int n)
        : n(n), g(n + 1), dfn(n + 1, 0), low(n + 1, 0), is_cut(n + 1, 0) {}

    void add_edge(int u, int v) {
        if (u == v) return;  // 忽略自环
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void dfs(int u, int root) {
        dfn[u] = low[u] = ++timer;
        stk.push_back(u);
        if (u == root && g[u].empty()) {  // 孤立点单独成点双
            vdcc.push_back({u});
            stk.pop_back();
            return;
        }
        int child = 0;
        for (int v : g[u]) {
            if (!dfn[v]) {
                child++;
                dfs(v, root);
                low[u] = std::min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    if (u != root || child >= 2) is_cut[u] = 1;
                    std::vector<int> comp;
                    while (true) {
                        int x = stk.back();
                        stk.pop_back();
                        comp.push_back(x);
                        if (x == v) break;
                    }
                    comp.push_back(u);  // 割点 u 可能属于多个点双，留在栈中
                    vdcc.push_back(std::move(comp));
                }
            } else {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
    }

    void run() {
        for (int i = 1; i <= n; i++) {
            if (!dfn[i]) {
                stk.clear();
                dfs(i, i);
            }
        }
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    TarjanVDCC solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        solver.add_edge(u, v);
    }
    solver.run();
    std::vector<int> cuts;
    for (int i = 1; i <= n; i++) if (solver.is_cut[i]) cuts.push_back(i);
    std::cout << cuts.size() << '\n';
    for (int x : cuts) std::cout << x << ' ';
    std::cout << '\n';
    return 0;
}
