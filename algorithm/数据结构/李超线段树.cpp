/*
 * 李超线段树（Li Chao Segment Tree）
 * 功能：维护若干条直线 / 线段 y = k*x + b，支持单点查询在 x 处的最大（或最小）值
 * 复杂度：
 *   - 全局插入直线：O(log V)
 *   - 区间插入线段：O(log^2 V)
 *   - 单点查询最值：O(log V)
 * 适用场景：
 *   - 斜率优化 DP 中 x 与 k 均不单调时，直接用李超线段树替代动态凸包，代码短、零分类讨论！
 *   - 平面线段集合在某垂直线 x 处的最高/最低点查询
 * 说明：本模板支持对离散化横坐标数组 xs[1..m] 建立，因此 x 可为任意 [-1e9, 1e9] 整数或浮点数。
 */
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using ll = long long;
const ll NEG_INF = -(1LL << 62);

struct LiChaoTree {
    struct Line {
        ll k, b;
        ll eval(ll x) const { return k * x + b; }
    };

    int n;               // 离散化后的下标个数（1..n）
    std::vector<ll> xs;       // xs[i] 表示下标 i 对应的真实横坐标（1-indexed）
    std::vector<Line> lines;  // 存已插入的所有线段，0 号为哨兵 (-INF)
    std::vector<int> tr;      // tr[u] 为节点 u 维护的优势线段编号

    // 方式 1：按离散化横坐标表建树（xs 升序，0-indexed 传入，内部转为 1-indexed）
    explicit LiChaoTree(const std::vector<ll>& coords) : n((int)coords.size()), xs(n + 1), tr(4 * n + 5, 0) {
        for (int i = 1; i <= n; i++) xs[i] = coords[i - 1];
        lines.push_back({0, NEG_INF});
    }

    // 方式 2：直接按连续整数横坐标 [1..max_x] 建树
    explicit LiChaoTree(int max_x) : n(max_x), xs(max_x + 1), tr(4 * max_x + 5, 0) {
        std::iota(xs.begin(), xs.end(), 0);
        lines.push_back({0, NEG_INF});
    }

    // 判断线段 a 在坐标 x 处是否严格优于线段 b（若求最小值，改为 < 即可）
    bool better(int a, int b, ll x) const {
        ll va = lines[a].eval(x), vb = lines[b].eval(x);
        if (va != vb) return va > vb;
        return a < b;  // 值相同时取编号更小（按需修改）
    }

    void push_line(int u, int l, int r, int id) {
        int mid = (l + r) >> 1;
        if (better(id, tr[u], xs[mid])) std::swap(tr[u], id);
        if (l == r || id == 0) return;
        if (better(id, tr[u], xs[l])) push_line(u << 1, l, mid, id);
        if (better(id, tr[u], xs[r])) push_line(u << 1 | 1, mid + 1, r, id);
    }

    void add_seg(int u, int l, int r, int ql, int qr, int id) {
        if (ql <= l && r <= qr) { push_line(u, l, r, id); return; }
        int mid = (l + r) >> 1;
        if (ql <= mid) add_seg(u << 1, l, mid, ql, qr, id);
        if (qr > mid) add_seg(u << 1 | 1, mid + 1, r, ql, qr, id);
    }

    // 对下标区间 [ql, qr] 插入线段 y = k*x + b，返回其编号（求最小值时可插入 (-k, -b) 再取负）
    int insert_segment(int ql, int qr, ll k, ll b) {
        int id = (int)lines.size();
        lines.push_back({k, b});
        if (ql <= qr) add_seg(1, 1, n, std::max(1, ql), std::min(n, qr), id);
        return id;
    }

    // 全局插入直线 y = k*x + b
    int insert_line(ll k, ll b) {
        int id = (int)lines.size();
        lines.push_back({k, b});
        push_line(1, 1, n, id);
        return id;
    }

    // 查询下标 pos（对应横坐标 xs[pos]）处的最大函数值
    ll query_val(int u, int l, int r, int pos) const {
        ll res = lines[tr[u]].eval(xs[pos]);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (pos <= mid) return std::max(res, query_val(u << 1, l, mid, pos));
        return std::max(res, query_val(u << 1 | 1, mid + 1, r, pos));
    }

    ll query(int pos) const { return query_val(1, 1, n, pos); }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 简单示例：维护若干直线求单点最大值
    int q, max_x = 100000;
    if (!(std::cin >> q)) return 0;
    LiChaoTree lct(max_x);
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 1) {
            ll k, b;
            std::cin >> k >> b;
            lct.insert_line(k, b);
        } else {
            int x;
            std::cin >> x;
            std::cout << lct.query(x) << '\n';
        }
    }
    return 0;
}
