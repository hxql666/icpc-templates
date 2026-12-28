/*
 * 线段树（区间加 + 区间乘 + 区间和 + 区间最值 + 线段树上二分）
 * 复杂度：建树 O(n)，单次修改/查询/线段树上二分 O(log n)
 * 优化：不在 Node 中存 l, r 减少内存占用与缓存未命中；先乘后加懒标记规则通用且清晰
 */
#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

/* ===== 版本 1：区间加、区间乘、区间和（模 mod，洛谷 P3373） ===== */
struct MulAddSegTree {
    int n;
    ll mod;
    std::vector<ll> sum, add_tag, mul_tag;

    MulAddSegTree(int n, ll mod)
        : n(n), mod(mod), sum(4 * n + 5, 0), add_tag(4 * n + 5, 0), mul_tag(4 * n + 5, 1) {}

    void pushup(int u) { sum[u] = (sum[u << 1] + sum[u << 1 | 1]) % mod; }

    void apply(int u, int len, ll m, ll a) {
        sum[u] = (sum[u] * m + a * len) % mod;
        mul_tag[u] = mul_tag[u] * m % mod;
        add_tag[u] = (add_tag[u] * m + a) % mod;
    }

    void pushdown(int u, int l, int r) {
        if (mul_tag[u] == 1 && add_tag[u] == 0) return;
        int mid = (l + r) >> 1;
        apply(u << 1, mid - l + 1, mul_tag[u], add_tag[u]);
        apply(u << 1 | 1, r - mid, mul_tag[u], add_tag[u]);
        mul_tag[u] = 1;
        add_tag[u] = 0;
    }

    void build(int u, int l, int r, const std::vector<ll>& a) {
        mul_tag[u] = 1;
        add_tag[u] = 0;
        if (l == r) {
            sum[u] = (a[l] % mod + mod) % mod;
            return;
        }
        int mid = (l + r) >> 1;
        build(u << 1, l, mid, a);
        build(u << 1 | 1, mid + 1, r, a);
        pushup(u);
    }

    void modify(int u, int l, int r, int ql, int qr, ll m, ll a) {
        if (ql <= l && r <= qr) { apply(u, r - l + 1, m, a); return; }
        pushdown(u, l, r);
        int mid = (l + r) >> 1;
        if (ql <= mid) modify(u << 1, l, mid, ql, qr, m, a);
        if (qr > mid) modify(u << 1 | 1, mid + 1, r, ql, qr, m, a);
        pushup(u);
    }

    ll query(int u, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return sum[u];
        pushdown(u, l, r);
        int mid = (l + r) >> 1;
        ll res = 0;
        if (ql <= mid) res += query(u << 1, l, mid, ql, qr);
        if (qr > mid) res += query(u << 1 | 1, mid + 1, r, ql, qr);
        return res % mod;
    }

    void range_mul(int l, int r, ll k) { modify(1, 1, n, l, r, (k % mod + mod) % mod, 0); }
    void range_add(int l, int r, ll k) { modify(1, 1, n, l, r, 1, (k % mod + mod) % mod); }
    ll range_sum(int l, int r) { return query(1, 1, n, l, r); }
};

/* ===== 版本 2：区间加 + 区间最大值 + 线段树上二分（O(log n) 找区间内首个 >= val 的位置） ===== */
struct MaxSegTree {
    static constexpr ll NEG_INF = -(1LL << 60);
    int n;
    std::vector<ll> mx, add_tag;

    explicit MaxSegTree(int n) : n(n), mx(4 * n + 5, NEG_INF), add_tag(4 * n + 5, 0) {}

    void apply(int u, ll v) { mx[u] += v; add_tag[u] += v; }

    void pushdown(int u) {
        if (!add_tag[u]) return;
        apply(u << 1, add_tag[u]);
        apply(u << 1 | 1, add_tag[u]);
        add_tag[u] = 0;
    }

    void build(int u, int l, int r, const std::vector<ll>& a) {
        add_tag[u] = 0;
        if (l == r) { mx[u] = a[l]; return; }
        int mid = (l + r) >> 1;
        build(u << 1, l, mid, a);
        build(u << 1 | 1, mid + 1, r, a);
        mx[u] = std::max(mx[u << 1], mx[u << 1 | 1]);
    }

    void range_add(int u, int l, int r, int ql, int qr, ll v) {
        if (ql <= l && r <= qr) { apply(u, v); return; }
        pushdown(u);
        int mid = (l + r) >> 1;
        if (ql <= mid) range_add(u << 1, l, mid, ql, qr, v);
        if (qr > mid) range_add(u << 1 | 1, mid + 1, r, ql, qr, v);
        mx[u] = std::max(mx[u << 1], mx[u << 1 | 1]);
    }

    // 线段树上二分：返回 [ql, qr] 中第一个满足 a[i] >= val 的下标，不存在返回 -1
    int find_first_ge(int u, int l, int r, int ql, int qr, ll val) {
        if (qr < l || r < ql || mx[u] < val) return -1;
        if (l == r) return l;
        pushdown(u);
        int mid = (l + r) >> 1;
        int res = find_first_ge(u << 1, l, mid, ql, qr, val);
        if (res != -1) return res;
        return find_first_ge(u << 1 | 1, mid + 1, r, ql, qr, val);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    ll mod;
    if (!(std::cin >> n >> m >> mod)) return 0;
    std::vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) std::cin >> a[i];

    MulAddSegTree seg(n, mod);
    seg.build(1, 1, n, a);
    while (m--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 1) { ll k; std::cin >> k; seg.range_mul(l, r, k); }
        else if (op == 2) { ll k; std::cin >> k; seg.range_add(l, r, k); }
        else std::cout << seg.range_sum(l, r) << '\n';
    }
    return 0;
}
