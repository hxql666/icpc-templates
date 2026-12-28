/*
 * 回滚莫队（只增不减莫队，AT_joisc2014_c 历史研究）
 * 适用场景：支持快速「添加」但不易「删除」的区间统计（如区间众数、最大 val * cnt[val]）
 * 复杂度：时间 O(n * sqrt(m))
 * 关键规范与优化：
 *   1. 同块内必须严格按 r 升序排序（不可使用奇偶排序！）
 *   2. 严禁每块 memset 清空整个 cnt 数组！块结束时仅撤销 R 指针扫过的元素，保证极小常数
 */
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

using ll = long long;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<ll> raw(n + 1), vals;
    vals.reserve(n);
    for (int i = 1; i <= n; i++) {
        std::cin >> raw[i];
        vals.push_back(raw[i]);
    }
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());

    std::vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        a[i] = (int)(std::lower_bound(vals.begin(), vals.end(), raw[i]) - vals.begin());
    }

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

    // 回滚莫队：不同块按 blk 升序，同块必须严格按 r 升序
    std::sort(qs.begin(), qs.end(), [](const Query& x, const Query& y) {
        if (x.blk != y.blk) return x.blk < y.blk;
        return x.r < y.r;
    });

    std::vector<int> cnt(vals.size(), 0);
    std::vector<ll> ans(m, 0);

    auto add = [&](int pos, ll& cur) {
        int id = a[pos];
        cnt[id]++;
        cur = std::max(cur, (ll)cnt[id] * vals[id]);
    };

    for (int i = 0; i < m; ) {
        int blk = qs[i].blk;
        int blk_r = std::min(n, (blk + 1) * B);  // 当前块右端点（1-indexed）
        int j = i;
        while (j < m && qs[j].blk == blk) j++;

        // 1. 同块内短询问：直接暴力计算并撤销
        int p = i;
        while (p < j && qs[p].r <= blk_r) {
            ll cur = 0;
            for (int k = qs[p].l; k <= qs[p].r; k++) add(k, cur);
            ans[qs[p].id] = cur;
            for (int k = qs[p].l; k <= qs[p].r; k++) cnt[a[k]]--;
            p++;
        }

        // 2. 跨块询问：R 从 blk_r 向右单调扩展，L 每次从 blk_r+1 向左扩展后回滚
        int R = blk_r;
        ll cur = 0;
        for (; p < j; p++) {
            while (R < qs[p].r) add(++R, cur);
            ll backup = cur;
            int L = blk_r + 1;
            while (L > qs[p].l) add(--L, cur);
            ans[qs[p].id] = cur;
            while (L <= blk_r) cnt[a[L++]]--;
            cur = backup;
        }

        // 精准撤销 R 扩展过的计数，彻底替代整表 memset
        for (int k = blk_r + 1; k <= R; k++) cnt[a[k]]--;
        i = j;
    }

    for (int i = 0; i < m; i++) std::cout << ans[i] << '\n';
    return 0;
}
