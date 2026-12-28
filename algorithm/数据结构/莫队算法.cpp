/*
 * 普通莫队算法（Mo's Algorithm）
 * 复杂度：时间 O(n * sqrt(m))，块长 B = max(1, (int)(n / sqrt(m)))
 * 关键优化与规范：
 *   1. 真正的奇偶化排序：奇数块 r 升序，偶数块 r 降序，减少约 30%~50% 指针移动
 *   2. 指针移动铁律：永远「先扩展、再收缩」（防出现 l > r + 1 导致计数变负或状态非法）
 * 例题：离线查询区间 [l, r] 内不同元素种类数
 */
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> a(n + 1), vals;
    vals.reserve(n);
    for (int i = 1; i <= n; i++) {
        std::cin >> a[i];
        vals.push_back(a[i]);
    }
    // 离散化值域，避免大值域开超大 cnt 数组
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    for (int i = 1; i <= n; i++) {
        a[i] = (int)(std::lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
    }

    int m;
    std::cin >> m;
    int B = std::max(1, (int)(n / std::max(1.0, std::sqrt((double)m))));

    struct Query {
        int l, r, id, blk;
    };
    std::vector<Query> qs(m);
    for (int i = 0; i < m; i++) {
        int l, r;
        std::cin >> l >> r;
        qs[i] = {l, r, i, (l - 1) / B};
    }

    // 奇偶化排序
    std::sort(qs.begin(), qs.end(), [](const Query& x, const Query& y) {
        if (x.blk != y.blk) return x.blk < y.blk;
        return (x.blk & 1) ? (x.r > y.r) : (x.r < y.r);
    });

    std::vector<int> cnt(vals.size(), 0), ans(m, 0);
    int cur = 0;
    auto add = [&](int pos) {
        if (cnt[a[pos]]++ == 0) cur++;
    };
    auto del = [&](int pos) {
        if (--cnt[a[pos]] == 0) cur--;
    };

    int L = 1, R = 0;
    for (const auto& q : qs) {
        // 先扩后缩
        while (L > q.l) add(--L);
        while (R < q.r) add(++R);
        while (L < q.l) del(L++);
        while (R > q.r) del(R--);
        ans[q.id] = cur;
    }

    for (int i = 0; i < m; i++) std::cout << ans[i] << '\n';
    return 0;
}
