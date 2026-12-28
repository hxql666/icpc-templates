/*
 * 拓扑排序（Kahn 算法，支持普通拓扑序与字典序最小拓扑序）
 * 复杂度：
 *   - 普通拓扑序：O(n + m)
 *   - 字典序最小拓扑序（小根堆）：O((n + m) log n)
 * 作用：DAG 判环（返回序列长度 < n 则存在环）、DAG 上 DP 的遍历顺序
 */
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

// 普通拓扑排序（1-indexed）；若存在环返回空 vector
std::vector<int> topo_sort(int n, const std::vector<std::vector<int>>& g) {
    std::vector<int> indeg(n + 1, 0);
    for (int u = 1; u <= n; u++)
        for (int v : g[u]) indeg[v]++;

    std::queue<int> q;
    for (int i = 1; i <= n; i++)
        if (indeg[i] == 0) q.push(i);

    std::vector<int> ord;
    ord.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ord.push_back(u);
        for (int v : g[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    if ((int)ord.size() < n) return {};
    return ord;
}

// 字典序最小拓扑排序（将 queue 换为小根堆 priority_queue）
std::vector<int> lex_min_topo_sort(int n, const std::vector<std::vector<int>>& g) {
    std::vector<int> indeg(n + 1, 0);
    for (int u = 1; u <= n; u++)
        for (int v : g[u]) indeg[v]++;

    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    for (int i = 1; i <= n; i++)
        if (indeg[i] == 0) pq.push(i);

    std::vector<int> ord;
    ord.reserve(n);
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        ord.push_back(u);
        for (int v : g[u]) {
            if (--indeg[v] == 0) pq.push(v);
        }
    }
    if ((int)ord.size() < n) return {};
    return ord;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::vector<int>> g(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
    }
    auto ord = topo_sort(n, g);
    if (ord.empty()) std::cout << -1 << '\n';
    else {
        for (int i = 0; i < n; i++) std::cout << ord[i] << " \n"[i + 1 == n];
    }
    return 0;
}
