/*
 * 可持久化权值线段树（主席树）
 * 功能：静态区间第 k 小、区间内值域 [x, y] 的元素个数与权值和
 * 复杂度：建树 O(n log n)，单次查询 O(log n)，空间 O(n log n)
 * 优化：空树直接复用 0 号哨兵节点，免去 build(1, len) 节省 2*n 个节点空间；节点池预留 32*n 防越界
 */
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;

struct ChairmanTree {
    struct Node {
        int ls = 0, rs = 0;
        int cnt = 0;
        ll sum = 0;
    };

    int V;                 // 离散化值域上限 [1..V]
    std::vector<Node> tr;
    std::vector<int> root;      // root[i] 表示前 i 个元素对应的版本根

    ChairmanTree(int n, int max_val) : V(max_val), root(n + 1, 0) {
        tr.reserve((std::size_t)n * 24 + 16);
        tr.push_back(Node{});  // 0 号空节点
    }

    int update(int pre, int l, int r, int pos, ll val) {
        int u = (int)tr.size();
        tr.push_back(tr[pre]);
        tr[u].cnt++;
        tr[u].sum += val;
        if (l == r) return u;
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            int child = update(tr[pre].ls, l, mid, pos, val);
            tr[u].ls = child;  // 注意：不可直接写 tr[u].ls = update(...)，push_back 可能导致 vector 重分配使引用失效
        } else {
            int child = update(tr[pre].rs, mid + 1, r, pos, val);
            tr[u].rs = child;
        }
        return u;
    }

    // 查询区间 [L, R]（即版本 root[L-1] 与 root[R] 做差）的第 k 小离散化编号
    int kth(int u, int v, int l, int r, int k) const {
        if (l == r) return l;
        int left_cnt = tr[tr[v].ls].cnt - tr[tr[u].ls].cnt;
        int mid = (l + r) >> 1;
        if (k <= left_cnt) return kth(tr[u].ls, tr[v].ls, l, mid, k);
        return kth(tr[u].rs, tr[v].rs, mid + 1, r, k - left_cnt);
    }

    // 查询区间内离散化值域 [ql, qr] 的 {元素个数, 权值和}
    std::pair<int, ll> query_range(int u, int v, int l, int r, int ql, int qr) const {
        if (ql <= l && r <= qr) {
            return {tr[v].cnt - tr[u].cnt, tr[v].sum - tr[u].sum};
        }
        int mid = (l + r) >> 1;
        std::pair<int, ll> res = {0, 0};
        if (ql <= mid) {
            auto p = query_range(tr[u].ls, tr[v].ls, l, mid, ql, qr);
            res.first += p.first;
            res.second += p.second;
        }
        if (qr > mid) {
            auto p = query_range(tr[u].rs, tr[v].rs, mid + 1, r, ql, qr);
            res.first += p.first;
            res.second += p.second;
        }
        return res;
    }
};

// 例题：洛谷 P3834 静态区间第 k 小
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<int> a(n + 1), nums;
    nums.reserve(n);
    for (int i = 1; i <= n; i++) {
        std::cin >> a[i];
        nums.push_back(a[i]);
    }
    std::sort(nums.begin(), nums.end());
    nums.erase(std::unique(nums.begin(), nums.end()), nums.end());
    int V = (int)nums.size();

    ChairmanTree ct(n, V);
    for (int i = 1; i <= n; i++) {
        int id = (int)(std::lower_bound(nums.begin(), nums.end(), a[i]) - nums.begin()) + 1;
        ct.root[i] = ct.update(ct.root[i - 1], 1, V, id, a[i]);
    }

    while (m--) {
        int l, r, k;
        std::cin >> l >> r >> k;
        int id = ct.kth(ct.root[l - 1], ct.root[r], 1, V, k);
        std::cout << nums[id - 1] << '\n';
    }
    return 0;
}
