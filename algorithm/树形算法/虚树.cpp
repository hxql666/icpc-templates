/*
 * 虚树（Virtual Tree，二次排序建树法）
 * 复杂度：预处理 O(n log n)，单次询问构建虚树 O(k log k)（k 为关键点个数）
 * 优势：相比单调栈法更短更不易写错，只需两次按 dfn 排序 + O(1) DFS 序 LCA 即可建树！
 * 使用方法：
 *   1. 传入关键点数组 keys，调用 build_virtual(keys, include_root) 返回虚树根节点
 *   2. 虚树边存于 vg[u]（边权可设为两点的原树距离 dist[v] - dist[u] 或最小边权）
 *   3. 本次询问用完后，仅清空 used_nodes 中节点的 vg 与标记，保证总复杂度 O(sum(k log k))
 */
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

struct VirtualTree {
    int n, timer = 0, LOG = 0;
    std::vector<std::vector<std::pair<int, ll>>> g;
    std::vector<int> dfn, dep;
    std::vector<ll> dist, min_edge;  // min_edge[u]: 根到 u 路径上的最小边权（按需维护）
    std::vector<std::vector<int>> st;

    // 虚树临时邻接表与关键点标记（跨询问复用，每次只清理用过的点）
    std::vector<std::vector<std::pair<int, ll>>> vg;
    std::vector<char> is_key;
    std::vector<int> used_nodes;

    explicit VirtualTree(int n)
        : n(n), g(n + 1), dfn(n + 1), dep(n + 1), dist(n + 1),
          min_edge(n + 1, INF), vg(n + 1), is_key(n + 1, 0) {}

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
            min_edge[v] = std::min(min_edge[u], w);
            dfs(v, u);
        }
    }

    void build(int root = 1) {
        LOG = std::__lg(std::max(1, n)) + 1;
        st.assign(LOG, std::vector<int>(n + 1, 0));
        timer = 0;
        dep[root] = 0;
        dist[root] = 0;
        min_edge[root] = INF;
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
        l++;
        int k = std::__lg(r - l + 1);
        return higher(st[k][l], st[k][r - (1 << k) + 1]);
    }

    // 二次排序建虚树：返回虚树根节点，所有涉及到的点保存在 used_nodes 中
    int build_virtual(std::vector<int> keys, bool include_root = true, int root = 1) {
        for (int x : keys) is_key[x] = 1;
        if (include_root) keys.push_back(root);

        auto cmp = [&](int a, int b) { return dfn[a] < dfn[b]; };
        std::sort(keys.begin(), keys.end(), cmp);
        keys.erase(std::unique(keys.begin(), keys.end()), keys.end());

        int m = (int)keys.size();
        for (int i = 0; i + 1 < m; i++) {
            keys.push_back(lca(keys[i], keys[i + 1]));
        }
        std::sort(keys.begin(), keys.end(), cmp);
        keys.erase(std::unique(keys.begin(), keys.end()), keys.end());

        used_nodes = keys;
        for (int i = 0; i + 1 < (int)keys.size(); i++) {
            int p = lca(keys[i], keys[i + 1]);
            int v = keys[i + 1];
            vg[p].push_back({v, dist[v] - dist[p]});  // 虚边权为原树距离
        }
        return keys[0];
    }

    void clear_virtual() {
        for (int u : used_nodes) {
            vg[u].clear();
            is_key[u] = 0;
        }
        used_nodes.clear();
    }

    // 示例 DP（洛谷 P2495 消耗战）：断开根 1 与所有关键点的最小割边代价
    ll dp_cut(int u) {
        ll sum = 0;
        for (auto [v, _] : vg[u]) {
            if (is_key[v]) sum += min_edge[v];
            else sum += std::min(min_edge[v], dp_cut(v));
        }
        return sum;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    VirtualTree vt(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        vt.add_edge(u, v, w);
    }
    vt.build(1);

    int q;
    std::cin >> q;
    while (q--) {
        int k;
        std::cin >> k;
        std::vector<int> keys(k);
        for (int i = 0; i < k; i++) std::cin >> keys[i];
        int vrt = vt.build_virtual(keys, true, 1);
        std::cout << vt.dp_cut(vrt) << '\n';
        vt.clear_virtual();
    }
    return 0;
}
