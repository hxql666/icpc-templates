/*
 * CDQ 分治（标准三维偏序模板：洛谷 P3810 陌上花开）
 * 问题：给定 n 个三元组 (a_i, b_i, c_i)，求对每个 i 满足 a_j <= a_i, b_j <= b_i, c_j <= c_i (j != i) 的个数
 * 复杂度：时间 O(n log n log K)，空间 O(n + K)
 * 关键修复与优化：
 *   1. 严禁在分治层内 memset/fill 整个树状数组（否则退化为 O(n^2)）！必须逐个撤销修改过的元素！
 *   2. 使用归并排序按 b 维护有序，省去每层重复 std::sort，常数极优。
 *   3. 相同三元组需先合并去重并记录权重 cnt，防止彼此漏算偏序。
 */
#include <algorithm>
#include <iostream>
#include <vector>

struct BIT {
    int n;
    std::vector<int> tr;
    explicit BIT(int n) : n(n), tr(n + 1, 0) {}

    void add(int x, int v) {
        for (; x <= n; x += x & -x) tr[x] += v;
    }

    int sum(int x) const {
        int res = 0;
        for (; x > 0; x -= x & -x) res += tr[x];
        return res;
    }
};

struct Item {
    int a, b, c;
    int cnt;   // 该完全相同三元组的个数
    int ans;   // 偏序小于等于它的其他三元组个数（不含自身组内）
};

void cdq(std::vector<Item>& v, std::vector<Item>& tmp, int l, int r, BIT& bit) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(v, tmp, l, mid, bit);
    cdq(v, tmp, mid + 1, r, bit);

    // 此时 [l, mid] 和 [mid+1, r] 均已按 b 升序，且左半所有元素的 a <= 右半所有元素的 a
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (v[i].b <= v[j].b) {
            bit.add(v[i].c, v[i].cnt);
            tmp[k++] = v[i++];
        } else {
            v[j].ans += bit.sum(v[j].c);
            tmp[k++] = v[j++];
        }
    }
    while (j <= r) {
        v[j].ans += bit.sum(v[j].c);
        tmp[k++] = v[j++];
    }

    // 精准撤销：只把左半已加入 BIT 的 [l, i) 减回去，绝不全表清空！
    for (int p = l; p < i; p++) bit.add(v[p].c, -v[p].cnt);

    while (i <= mid) tmp[k++] = v[i++];
    for (int p = l; p <= r; p++) v[p] = tmp[p];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, K;
    if (!(std::cin >> n >> K)) return 0;
    std::vector<Item> raw(n);
    for (int i = 0; i < n; i++) {
        std::cin >> raw[i].a >> raw[i].b >> raw[i].c;
        raw[i].cnt = 1;
        raw[i].ans = 0;
    }

    std::sort(raw.begin(), raw.end(), [](const Item& x, const Item& y) {
        if (x.a != y.a) return x.a < y.a;
        if (x.b != y.b) return x.b < y.b;
        return x.c < y.c;
    });

    // 合并完全相同的三元组
    std::vector<Item> v;
    v.reserve(n);
    for (const auto& it : raw) {
        if (!v.empty() && v.back().a == it.a && v.back().b == it.b && v.back().c == it.c) {
            v.back().cnt++;
        } else {
            v.push_back(it);
        }
    }

    std::vector<Item> tmp(v.size());
    BIT bit(K);
    if (!v.empty()) cdq(v, tmp, 0, (int)v.size() - 1, bit);

    // 统计每种排名 d = f(i) 的元素个数
    std::vector<int> bucket(n, 0);
    for (const auto& it : v) {
        bucket[it.ans + it.cnt - 1] += it.cnt;  // 加上同组内的其他 cnt - 1 个相同元素
    }
    for (int d = 0; d < n; d++) std::cout << bucket[d] << '\n';
    return 0;
}
