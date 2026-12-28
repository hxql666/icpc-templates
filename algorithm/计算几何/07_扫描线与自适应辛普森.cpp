/*
 * 计算几何 07：扫描线（矩形面积并）+ 自适应辛普森积分（Adaptive Simpson）
 * 复杂度：
 *   - 扫描线矩形面积并：O(n log n)（无需 pushdown，利用区间加减成对抵消性质）
 *   - 自适应辛普森积分：常用于曲边面积、多圆面积并、不规则函数定积分
 */
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

using ll = long long;
using ld = double;

/* ===== 1. 扫描线求矩形面积并（支持整数坐标，精确无误差！） =====
 * 矩形表示为 (x1, y1, x2, y2)，其中 x1 < x2, y1 < y2
 */
struct Rect {
    ll x1, y1, x2, y2;
};

struct ScanlineArea {
    struct Event {
        ll x;
        int y1, y2, delta;  // 离散化后的 y 区间 [y1, y2)
        bool operator<(const Event& o) const { return x < o.x; }
    };

    int m = 0;  // 线段树叶节点数 = ys.size() - 1
    std::vector<ll> ys;
    std::vector<int> cnt;
    std::vector<ll> len;

    void pushup(int u, int l, int r) {
        if (cnt[u] > 0) {
            len[u] = ys[r + 1] - ys[l];  // 当前节点整段被完全覆盖
        } else if (l == r) {
            len[u] = 0;
        } else {
            len[u] = len[u << 1] + len[u << 1 | 1];
        }
    }

    void update(int u, int l, int r, int ql, int qr, int delta) {
        if (ql <= l && r <= qr) {
            cnt[u] += delta;
            pushup(u, l, r);
            return;
        }
        int mid = (l + r) >> 1;
        if (ql <= mid) update(u << 1, l, mid, ql, qr, delta);
        if (qr > mid) update(u << 1 | 1, mid + 1, r, ql, qr, delta);
        pushup(u, l, r);
    }

    ll solve(const std::vector<Rect>& rects) {
        if (rects.empty()) return 0;
        ys.clear();
        ys.reserve(rects.size() * 2);
        for (const auto& rc : rects) {
            ys.push_back(rc.y1);
            ys.push_back(rc.y2);
        }
        std::sort(ys.begin(), ys.end());
        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
        m = (int)ys.size() - 1;
        if (m <= 0) return 0;

        std::vector<Event> evs;
        evs.reserve(rects.size() * 2);
        for (const auto& rc : rects) {
            if (rc.x1 >= rc.x2 || rc.y1 >= rc.y2) continue;
            int l = (int)(std::lower_bound(ys.begin(), ys.end(), rc.y1) - ys.begin());
            int r = (int)(std::lower_bound(ys.begin(), ys.end(), rc.y2) - ys.begin()) - 1;
            evs.push_back({rc.x1, l, r, 1});
            evs.push_back({rc.x2, l, r, -1});
        }
        std::sort(evs.begin(), evs.end());

        cnt.assign(4 * m + 5, 0);
        len.assign(4 * m + 5, 0);
        ll area = 0;
        for (std::size_t i = 0; i < evs.size(); i++) {
            if (i > 0) area += len[1] * (evs[i].x - evs[i - 1].x);
            update(1, 0, m - 1, evs[i].y1, evs[i].y2, evs[i].delta);
        }
        return area;
    }
};

/* ===== 2. 自适应辛普森积分（Adaptive Simpson） =====
 * 求 \int_l^r f(x) dx；强制至少递归 min_depth 层，防止对称采样点巧合导致提前终止
 */
template <class F>
ld simpson_val(const F& f, ld l, ld r) {
    return (f(l) + 4.0 * f((l + r) * 0.5) + f(r)) * (r - l) / 6.0;
}

template <class F>
ld adaptive_simpson_rec(const F& f, ld l, ld r, ld eps, ld whole, int depth) {
    ld mid = (l + r) * 0.5;
    ld left = simpson_val(f, l, mid);
    ld right = simpson_val(f, mid, r);
    if (depth <= 0 && std::fabs(left + right - whole) <= 15.0 * eps) {
        return left + right + (left + right - whole) / 15.0;
    }
    return adaptive_simpson_rec(f, l, mid, eps * 0.5, left, depth - 1)
         + adaptive_simpson_rec(f, mid, r, eps * 0.5, right, depth - 1);
}

template <class F>
ld adaptive_simpson(const F& f, ld l, ld r, ld eps = 1e-9, int min_depth = 3) {
    return adaptive_simpson_rec(f, l, r, eps, simpson_val(f, l, r), min_depth);
}

// 例题：洛谷 P5490 【模板】扫描线 & 矩形面积并
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<Rect> rects(n);
    for (int i = 0; i < n; i++) {
        std::cin >> rects[i].x1 >> rects[i].y1 >> rects[i].x2 >> rects[i].y2;
    }
    ScanlineArea solver;
    std::cout << solver.solve(rects) << '\n';
    return 0;
}
