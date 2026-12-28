/*
 * 树状数组（Fenwick Tree / BIT）
 * 包含：
 *   1. 单点修改 + 前缀查询 + O(n) 建树 + 树状数组上倍增二分 kth (O(log n) 查第 k 小！)
 *   2. 区间修改 + 区间查询（差分双树状数组，O(log n)）
 */
#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

/* ===== 1. 单点修改 + 区间查询 + 倍增二分 ===== */
struct Fenwick {
    int n;
    std::vector<ll> tr;

    explicit Fenwick(int n) : n(n), tr(n + 1, 0) {}

    // O(n) 线性建树（a 为 1-indexed）
    void build(const std::vector<ll>& a) {
        tr.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            tr[i] += a[i];
            int j = i + (i & -i);
            if (j <= n) tr[j] += tr[i];
        }
    }

    void add(int x, ll v) {
        for (; x <= n; x += x & -x) tr[x] += v;
    }

    ll sum(int x) const {
        ll res = 0;
        for (; x > 0; x -= x & -x) res += tr[x];
        return res;
    }

    ll range_sum(int l, int r) const { return l > r ? 0 : sum(r) - sum(l - 1); }

    // 树状数组上二分（要求所有元素非负）：返回最小下标 pos 使得 sum(pos) >= k
    // 若总和 < k，返回 n + 1；在权值树状数组上即为求第 k 小（常数远优于线段树）
    int kth(ll k) const {
        int pos = 0;
        for (int pw = 1 << std::__lg(std::max(1, n)); pw > 0; pw >>= 1) {
            if (pos + pw <= n && tr[pos + pw] < k) {
                pos += pw;
                k -= tr[pos];
            }
        }
        return pos + 1;
    }
};

/* ===== 2. 区间加 + 区间和（双差分树状数组） ===== */
struct RangeFenwick {
    int n;
    std::vector<ll> t1, t2;  // t1 维护 d[i]，t2 维护 i * d[i]

    explicit RangeFenwick(int n) : n(n), t1(n + 2, 0), t2(n + 2, 0) {}

    void add_point(int x, ll v) {
        for (int i = x; i <= n; i += i & -i) {
            t1[i] += v;
            t2[i] += v * x;
        }
    }

    // 区间 [l, r] 全部加 v
    void range_add(int l, int r, ll v) {
        add_point(l, v);
        if (r + 1 <= n) add_point(r + 1, -v);
    }

    ll prefix_sum(int x) const {
        ll s1 = 0, s2 = 0;
        for (int i = x; i > 0; i -= i & -i) {
            s1 += t1[i];
            s2 += t2[i];
        }
        return (x + 1) * s1 - s2;
    }

    ll range_sum(int l, int r) const {
        return l > r ? 0 : prefix_sum(r) - prefix_sum(l - 1);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    RangeFenwick fw(n);
    ll prev = 0;
    for (int i = 1; i <= n; i++) {
        ll x;
        std::cin >> x;
        fw.add_point(i, x - prev);
        prev = x;
    }
    while (m--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 1) {
            ll v;
            std::cin >> v;
            fw.range_add(l, r, v);
        } else {
            std::cout << fw.range_sum(l, r) << '\n';
        }
    }
    return 0;
}
