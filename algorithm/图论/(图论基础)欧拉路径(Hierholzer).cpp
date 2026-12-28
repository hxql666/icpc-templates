/*
 * 欧拉路径 / 欧拉回路（Hierholzer 算法，带当前弧优化 + 迭代防爆栈）
 * 复杂度：
 *   - 常规：O(n + m)
 *   - 字典序最小欧拉路径：排序邻接表 O(m log m) + 遍历 O(n + m)
 * 关键注意事项：
 *   1. 必须使用当前弧指针 ptr[u] 跳过已访问边，否则在菊花图/重边图退化为 O(m^2)！
 *   2. 迭代栈实现，彻底避免 m = 1e6 时递归爆栈。
 *   3. 结束后必须检验 path.size() == m + 1（防止图存在多个含边连通块导致漏边！）。
 */
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

/* ===== 1. 有向图欧拉路径 / 回路（1-indexed，字典序最小） ===== */
struct DirectedEuler {
    int n, m = 0;
    std::vector<std::vector<int>> g;
    std::vector<int> indeg, outdeg;

    explicit DirectedEuler(int n) : n(n), g(n + 1), indeg(n + 1, 0), outdeg(n + 1, 0) {}

    void add_edge(int u, int v) {
        g[u].push_back(v);
        outdeg[u]++;
        indeg[v]++;
        m++;
    }

    // 返回点序（长度 m + 1）；若不存在欧拉路径返回空 vector
    std::vector<int> solve(bool lex_min = true) {
        int start = 0, cnt_start = 0, cnt_end = 0;
        for (int i = 1; i <= n; i++) {
            if (outdeg[i] - indeg[i] == 1) start = i, cnt_start++;
            else if (indeg[i] - outdeg[i] == 1) cnt_end++;
            else if (in_out_bad(i)) return {};
        }
        if (!((cnt_start == 0 && cnt_end == 0) || (cnt_start == 1 && cnt_end == 1))) {
            return {};
        }
        if (start == 0) {  // 欧拉回路：取编号最小的非孤立点
            for (int i = 1; i <= n; i++) {
                if (outdeg[i] > 0) { start = i; break; }
            }
            if (start == 0) return {1};  // m == 0
        }

        if (lex_min) {
            for (int i = 1; i <= n; i++) std::sort(g[i].begin(), g[i].end());
        }

        std::vector<int> ptr(n + 1, 0), stk = {start}, path;
        path.reserve(m + 1);
        while (!stk.empty()) {
            int u = stk.back();
            if (ptr[u] < (int)g[u].size()) {
                stk.push_back(g[u][ptr[u]++]);
            } else {
                path.push_back(u);
                stk.pop_back();
            }
        }
        if ((int)path.size() != m + 1) return {};  // 存在不连通的边
        std::reverse(path.begin(), path.end());
        return path;
    }

    bool in_out_bad(int i) const { return indeg[i] != outdeg[i]; }
};

/* ===== 2. 无向图欧拉路径 / 回路（支持重边与自环，字典序最小） ===== */
struct UndirectedEuler {
    int n, m = 0;
    std::vector<std::vector<std::pair<int, int>>> g;  // (邻居 v, 边编号 eid)
    std::vector<int> deg;

    explicit UndirectedEuler(int n) : n(n), g(n + 1), deg(n + 1, 0) {}

    void add_edge(int u, int v) {
        int id = m++;
        g[u].push_back({v, id});
        if (u != v) g[v].push_back({u, id});
        deg[u]++;
        deg[v]++;
    }

    std::vector<int> solve(bool lex_min = true) {
        int start = 0, odd_cnt = 0;
        for (int i = 1; i <= n; i++) {
            if (deg[i] & 1) {
                odd_cnt++;
                if (start == 0) start = i;  // 取编号最小的奇度点作为起点
            }
        }
        if (odd_cnt != 0 && odd_cnt != 2) return {};
        if (start == 0) {
            for (int i = 1; i <= n; i++) {
                if (deg[i] > 0) { start = i; break; }
            }
            if (start == 0) return {1};
        }

        if (lex_min) {
            for (int i = 1; i <= n; i++) std::sort(g[i].begin(), g[i].end());
        }

        std::vector<int> ptr(n + 1, 0), stk = {start}, path;
        std::vector<char> used(m, 0);
        path.reserve(m + 1);

        while (!stk.empty()) {
            int u = stk.back();
            while (ptr[u] < (int)g[u].size() && used[g[u][ptr[u]].second]) ptr[u]++;
            if (ptr[u] < (int)g[u].size()) {
                auto [v, id] = g[u][ptr[u]++];
                used[id] = 1;
                stk.push_back(v);
            } else {
                path.push_back(u);
                stk.pop_back();
            }
        }
        if ((int)path.size() != m + 1) return {};
        std::reverse(path.begin(), path.end());
        return path;
    }
};

// 例题：洛谷 P7771 【模板】欧拉路径（有向图字典序最小）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    DirectedEuler eu(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        eu.add_edge(u, v);
    }
    auto path = eu.solve(true);
    if (path.empty()) std::cout << "No\n";
    else {
        for (std::size_t i = 0; i < path.size(); i++) {
            std::cout << path[i] << " \n"[i + 1 == path.size()];
        }
    }
    return 0;
}
