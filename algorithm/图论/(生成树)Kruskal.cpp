/*
 * Kruskal 最小生成树（稀疏图首选）
 * 复杂度：O(m log m)
 * 扩展提示（Kruskal 重构树）：
 *   合并两个连通块 rx, ry 时，新建虚点 id = ++tot，点权 val[id] = e.w，
 *   连有向边 id -> rx、id -> ry，并将并查集中两者的根均指向 id；
 *   重构后任意两点 u, v 路径上边权最大值 == 两点在重构树上 LCA 的点权！
 */
#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

using ll = long long;

struct Edge {
    int u, v;
    ll w;
    bool operator<(const Edge& o) const { return w < o.w; }
};

// 返回 {是否连通, 最小生成树总边权}
std::pair<bool, ll> kruskal(int n, std::vector<Edge>& edges) {
    std::sort(edges.begin(), edges.end());
    std::vector<int> fa(n + 1), sz(n + 1, 1);
    std::iota(fa.begin(), fa.end(), 0);

    auto find = [&](int x) {
        while (x != fa[x]) x = fa[x] = fa[fa[x]];
        return x;
    };

    ll total = 0;
    int picked = 0;
    for (const auto& e : edges) {
        int rx = find(e.u), ry = find(e.v);
        if (rx == ry) continue;
        if (sz[rx] < sz[ry]) std::swap(rx, ry);
        fa[ry] = rx;
        sz[rx] += sz[ry];
        total += e.w;
        if (++picked == n - 1) break;
    }
    return {picked == n - 1, total};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<Edge> edges(m);
    for (int i = 0; i < m; i++) std::cin >> edges[i].u >> edges[i].v >> edges[i].w;

    auto [ok, ans] = kruskal(n, edges);
    if (!ok) std::cout << "impossible\n";
    else std::cout << ans << '\n';
    return 0;
}
