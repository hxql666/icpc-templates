/*
 * ST 表（Sparse Table，静态区间幂等查询：max / min / gcd / & / |）
 * 复杂度：预处理 O(n log n)，单次查询 O(1)
 * 优势：模板化 Op 仿函数，1-indexed，按实际 n 动态分配内存，杜绝数组越界与空间浪费
 */
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

template <class T, class Op>
struct SparseTable {
    int n = 0, LOG = 0;
    Op op;
    std::vector<std::vector<T>> st;

    SparseTable() = default;
    SparseTable(const std::vector<T>& a, Op op = Op()) { build(a, op); }

    // a 为 1-indexed 数组，有效下标 1..n（a.size() == n + 1）
    void build(const std::vector<T>& a, Op _op = Op()) {
        op = _op;
        n = (int)a.size() - 1;
        LOG = std::__lg(std::max(1, n)) + 1;
        st.assign(LOG, std::vector<T>(n + 1));
        for (int i = 1; i <= n; i++) st[0][i] = a[i];
        for (int k = 1; k < LOG; k++) {
            for (int i = 1; i + (1 << k) - 1 <= n; i++) {
                st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    // 查询闭区间 [l, r]
    T query(int l, int r) const {
        int k = std::__lg(r - l + 1);
        return op(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

struct MaxOp {
    int operator()(int a, int b) const { return a > b ? a : b; }
};
struct MinOp {
    int operator()(int a, int b) const { return a < b ? a : b; }
};
struct GcdOp {
    int operator()(int a, int b) const { return std::gcd(a, b); }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) std::cin >> a[i];

    SparseTable<int, MaxOp> st(a);
    while (m--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << st.query(l, r) << '\n';
    }
    return 0;
}
