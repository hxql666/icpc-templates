/*
 * 点分治（Centroid Decomposition）
 * 复杂度：
 *   - 排序双指针统计（距离 <= K 点对数）：O(n log^2 n)
 *   - 桶逐子树统计（判断距离 == K 是否存在）：O(n log n)
 * 关键易错点已修复：
 *   找到新重心 rt 后，原父节点方向的 sz[v] 不是该分支真实大小，
 *   必须修正为 (sz[v] > sz[u]) ? (comp_size - sz[u]) : sz[v]，才能保证严格 O(log n) 层递归！
 */
#include <algorithm>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

using ll = long long;
const int INF = 0x3f3f3f3f;

struct CentroidDecomp {
    int n;
    ll K;
    std::vector<std::vector<std::pair<int, ll>>> g;
    std::vector<char> del;
    std::vector<int> sz, maxp;
    std::vector<ll> dis;
    int rt = 0;
    ll ans = 0;

    CentroidDecomp(int n, ll K) : n(n), K(K), g(n + 1), del(n + 1, 0), sz(n + 1), maxp(n + 1) {}

    void add_edge(int u, int v, ll w) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    void get_root(int u, int fa, int total) {
        sz[u] = 1;
        maxp[u] = 0;
        for (auto [v, w] : g[u]) {
            if (v == fa || del[v]) continue;
            get_root(v, u, total);
            sz[u] += sz[v];
            maxp[u] = std::max(maxp[u], sz[v]);
        }
        maxp[u] = std::max(maxp[u], total - sz[u]);
        if (maxp[u] < maxp[rt]) rt = u;
    }

    void collect_dis(int u, int fa, ll d) {
        if (d > K) return;  // 非负边权剪枝；若含负边权请移除此行
        dis.push_back(d);
        for (auto [v, w] : g[u]) {
            if (v == fa || del[v]) continue;
            collect_dis(v, u, d + w);
        }
    }

    // 统计经过中心且初距为 d0 的连通块内，满足 dis[a] + dis[b] <= K 的无序点对数
    // 说明：若信息不可减（如求路径最大权值），改为逐子树收集后与之前子树的桶合并统计，最后用时间戳清空桶
    ll calc(int u, ll d0) {
        dis.clear();
        collect_dis(u, 0, d0);
        std::sort(dis.begin(), dis.end());
        ll res = 0;
        int l = 0, r = (int)dis.size() - 1;
        while (l < r) {
            if (dis[l] + dis[r] <= K) res += (r - l), l++;
            else r--;
        }
        return res;
    }

    void divide(int u, int comp_size) {
        ans += calc(u, 0);
        del[u] = 1;
        for (auto [v, w] : g[u]) {
            if (del[v]) continue;
            ans -= calc(v, w);  // 容斥减去同一子树内部路径
            // 修正子树真实大小（u 的原父方向 sz[v] > sz[u]）
            int sub_sz = (sz[v] > sz[u]) ? (comp_size - sz[u]) : sz[v];
            rt = 0;
            maxp[0] = INF;
            get_root(v, u, sub_sz);
            divide(rt, sub_sz);
        }
    }

    ll solve() {
        ans = 0;
        rt = 0;
        maxp[0] = INF;
        get_root(1, 0, n);
        divide(rt, n);
        return ans;
    }
};

// 例题：洛谷 P4178 Tree（树上距离 <= K 的点对数）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::tuple<int, int, ll>> edges(n - 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        edges[i] = {u, v, w};
    }
    ll K;
    std::cin >> K;
    CentroidDecomp cd(n, K);
    for (auto [u, v, w] : edges) cd.add_edge(u, v, w);
    std::cout << cd.solve() << '\n';
    return 0;
}
