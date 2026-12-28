/*
 * 无旋平衡树（FHQ Treap：权值平衡树 + 文艺平衡树区间翻转）
 * 复杂度：单次分裂 / 合并 / 插入 / 删除 / 查排名 / 第 k 小 / 区间翻转均期望 O(log n)
 * 关键修复：使用 mt19937 生成 32 位随机优先级，避免 MinGW 下 rand() 仅 15 位导致树高退化
 */
#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

using ll = long long;

static std::mt19937 treap_rng((std::uint32_t)std::chrono::steady_clock::now().time_since_epoch().count());

struct FHQTreap {
    struct Node {
        int ls = 0, rs = 0, sz = 0;
        ll val = 0;
        std::uint32_t pri = 0;
        bool rev = false;  // 文艺平衡树区间翻转标记
    };

    std::vector<Node> tr;
    int root = 0;

    explicit FHQTreap(int cap = 100000) {
        tr.reserve(cap + 5);
        tr.push_back(Node{});  // 0 号空节点
    }

    int new_node(ll v) {
        tr.push_back(Node{0, 0, 1, v, treap_rng(), false});
        return (int)tr.size() - 1;
    }

    void pushup(int u) {
        tr[u].sz = tr[tr[u].ls].sz + tr[tr[u].rs].sz + 1;
    }

    void pushdown(int u) {
        if (!u || !tr[u].rev) return;
        std::swap(tr[u].ls, tr[u].rs);
        if (tr[u].ls) tr[tr[u].ls].rev ^= 1;
        if (tr[u].rs) tr[tr[u].rs].rev ^= 1;
        tr[u].rev = false;
    }

    // 1. 按值分裂：x 中所有节点 <= key，y 中所有节点 > key（用于权值平衡树）
    void split_val(int u, ll key, int& x, int& y) {
        if (!u) { x = y = 0; return; }
        pushdown(u);
        if (tr[u].val <= key) {
            x = u;
            split_val(tr[u].rs, key, tr[u].rs, y);
        } else {
            y = u;
            split_val(tr[u].ls, key, x, tr[u].ls);
        }
        pushup(u);
    }

    // 2. 按排名/大小分裂：x 包含前 k 个元素，y 包含剩余元素（用于区间翻转等序列操作）
    void split_sz(int u, int k, int& x, int& y) {
        if (!u) { x = y = 0; return; }
        pushdown(u);
        int lsz = tr[tr[u].ls].sz;
        if (lsz + 1 <= k) {
            x = u;
            split_sz(tr[u].rs, k - lsz - 1, tr[u].rs, y);
        } else {
            y = u;
            split_sz(tr[u].ls, k, x, tr[u].ls);
        }
        pushup(u);
    }

    int merge(int x, int y) {
        if (!x || !y) return x | y;
        if (tr[x].pri < tr[y].pri) {
            pushdown(x);
            tr[x].rs = merge(tr[x].rs, y);
            pushup(x);
            return x;
        } else {
            pushdown(y);
            tr[y].ls = merge(x, tr[y].ls);
            pushup(y);
            return y;
        }
    }

    /* ===== 权值平衡树接口（洛谷 P3369） ===== */
    void insert(ll v) {
        int x, y;
        split_val(root, v, x, y);
        root = merge(merge(x, new_node(v)), y);
    }

    void erase(ll v) {
        int x, y, z;
        split_val(root, v, x, z);
        split_val(x, v - 1, x, y);
        if (y) y = merge(tr[y].ls, tr[y].rs);  // 仅删除一个 v
        root = merge(merge(x, y), z);
    }

    // v 的排名（严格小于 v 的元素个数 + 1）
    int get_rank(ll v) {
        int x, y;
        split_val(root, v - 1, x, y);
        int rk = tr[x].sz + 1;
        root = merge(x, y);
        return rk;
    }

    // 第 k 小的值（1-indexed；越界返回 LLONG_MIN）
    ll get_kth(int k) {
        if (k < 1 || k > tr[root].sz) return LLONG_MIN;
        int u = root;
        while (u) {
            pushdown(u);
            int lsz = tr[tr[u].ls].sz;
            if (k <= lsz) u = tr[u].ls;
            else if (k == lsz + 1) return tr[u].val;
            else k -= lsz + 1, u = tr[u].rs;
        }
        return LLONG_MIN;
    }

    ll get_pre(ll v) {
        int x, y;
        split_val(root, v - 1, x, y);
        int u = x;
        while (u && tr[u].rs) pushdown(u), u = tr[u].rs;
        ll res = u ? tr[u].val : LLONG_MIN;
        root = merge(x, y);
        return res;
    }

    ll get_suc(ll v) {
        int x, y;
        split_val(root, v, x, y);
        int u = y;
        while (u && tr[u].ls) pushdown(u), u = tr[u].ls;
        ll res = u ? tr[u].val : LLONG_MAX;
        root = merge(x, y);
        return res;
    }

    /* ===== 文艺平衡树接口（区间翻转，洛谷 P3391） ===== */
    void append(ll v) { root = merge(root, new_node(v)); }

    void reverse_range(int l, int r) {
        int x, y, z;
        split_sz(root, r, x, z);
        split_sz(x, l - 1, x, y);
        if (y) tr[y].rev ^= 1;
        root = merge(merge(x, y), z);
    }

    void inorder(int u, std::vector<ll>& out) {
        if (!u) return;
        pushdown(u);
        inorder(tr[u].ls, out);
        out.push_back(tr[u].val);
        inorder(tr[u].rs, out);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    FHQTreap treap(n);
    while (n--) {
        int op;
        ll x;
        std::cin >> op >> x;
        if (op == 1) treap.insert(x);
        else if (op == 2) treap.erase(x);
        else if (op == 3) std::cout << treap.get_rank(x) << '\n';
        else if (op == 4) std::cout << treap.get_kth((int)x) << '\n';
        else if (op == 5) std::cout << treap.get_pre(x) << '\n';
        else std::cout << treap.get_suc(x) << '\n';
    }
    return 0;
}
