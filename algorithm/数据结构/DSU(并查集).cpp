/*
 * 并查集全家桶（普通 DSU + 带权 DSU + 可撤销 DSU）
 * 复杂度：
 *   - 普通 / 带权 DSU：均摊 O(alpha(n))
 *   - 可撤销 DSU（RollbackDSU）：单次操作 O(log n)（不可路径压缩，用于线段树分治 / 回滚莫队）
 */
#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

/* ===== 1. 标准并查集（路径压缩 + 按大小合并） ===== */
struct DSU {
    std::vector<int> fa, sz;
    int comps;  // 当前连通块数量

    explicit DSU(int n) : fa(n + 1), sz(n + 1, 1), comps(n) {
        std::iota(fa.begin(), fa.end(), 0);
    }

    int find(int x) {
        while (x != fa[x]) x = fa[x] = fa[fa[x]];  // 路径减半，非递归防爆栈
        return x;
    }

    bool same(int x, int y) { return find(x) == find(y); }
    int size(int x) { return sz[find(x)]; }

    bool merge(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (sz[x] < sz[y]) std::swap(x, y);
        fa[y] = x;
        sz[x] += sz[y];
        comps--;
        return true;
    }
};

/* ===== 2. 带权并查集（维护节点差值：w[x] = val[x] - val[fa[x]]） =====
 * 适用场景：势能差查询、种类并查集（模 K 意义下加减即可）
 */
template <class T = long long>
struct WeightedDSU {
    std::vector<int> fa;
    std::vector<T> w;  // w[x] = x 相对 fa[x] 的权值差

    explicit WeightedDSU(int n) : fa(n + 1), w(n + 1, 0) {
        std::iota(fa.begin(), fa.end(), 0);
    }

    int find(int x) {
        if (fa[x] == x) return x;
        int r = find(fa[x]);
        w[x] += w[fa[x]];
        return fa[x] = r;
    }

    // 声明 val[x] - val[y] = d；若已有关系则检查是否矛盾
    bool merge(int x, int y, T d) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return (w[x] - w[y]) == d;
        fa[rx] = ry;
        w[rx] = d + w[y] - w[x];
        return true;
    }

    // 在 same(x, y) 前提下，返回 val[x] - val[y]
    T diff(int x, int y) {
        find(x);
        find(y);
        return w[x] - w[y];
    }
};

/* ===== 3. 可撤销并查集（按大小合并，支持回退到历史快照） ===== */
struct RollbackDSU {
    std::vector<int> fa, sz;
    std::vector<std::pair<int, int>> stk;  // 记录 (被挂接子根 y, 原父根 x)
    int comps;

    explicit RollbackDSU(int n) : fa(n + 1), sz(n + 1, 1), comps(n) {
        std::iota(fa.begin(), fa.end(), 0);
    }

    int find(int x) const {
        while (x != fa[x]) x = fa[x];  // 不可路径压缩
        return x;
    }

    int snapshot() const { return (int)stk.size(); }

    bool merge(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (sz[x] < sz[y]) std::swap(x, y);
        fa[y] = x;
        sz[x] += sz[y];
        stk.push_back({y, x});
        comps--;
        return true;
    }

    // 回退到快照状态 snap
    void rollback(int snap) {
        while ((int)stk.size() > snap) {
            auto [y, x] = stk.back();
            stk.pop_back();
            fa[y] = y;
            sz[x] -= sz[y];
            comps++;
        }
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    DSU dsu(n);
    while (m--) {
        int op, x, y;
        std::cin >> op >> x >> y;
        if (op == 1) dsu.merge(x, y);
        else std::cout << (dsu.same(x, y) ? "Y\n" : "N\n");
    }
    return 0;
}
