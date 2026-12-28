/*
 * 计算几何 06：最小圆覆盖（Welzl 随机增量法）+ 平面最近点对（分治归并法）
 * 复杂度：
 *   - 最小圆覆盖：期望时间 O(n)，空间 O(n)（必须先随机打乱点序！）
 *   - 平面最近点对：最坏时间 O(n log n)，空间 O(n)（按 y 归并避免每层排序）
 */
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using ld = double;
constexpr ld EPS = 1e-9;

inline int sgn(ld x) { return x < -EPS ? -1 : (x > EPS ? 1 : 0); }

struct Point {
    ld x = 0, y = 0;
    Point(ld x = 0, ld y = 0) : x(x), y(y) {}
    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(ld k) const { return {x * k, y * k}; }
    ld len2() const { return x * x + y * y; }
    ld len() const { return std::hypot(x, y); }
};

inline ld cross(const Point& a, const Point& b) { return a.x * b.y - a.y * b.x; }

struct Circle {
    Point o;
    ld r = 0;
    bool contains(const Point& p) const { return (p - o).len() <= r + EPS; }
};

// 两点定直径圆
Circle circle_from_2(const Point& a, const Point& b) {
    Point o = (a + b) * 0.5;
    return {o, (a - o).len()};
}

// 三点定外接圆（若三点共线退化为覆盖三点的最小直径圆）
Circle circle_from_3(const Point& a, const Point& b, const Point& c) {
    Point A = b - a, B = c - a;
    ld d = 2.0 * cross(A, B);
    if (sgn(d) == 0) {
        Circle c1 = circle_from_2(a, b);
        if (c1.contains(c)) return c1;
        Circle c2 = circle_from_2(a, c);
        if (c2.contains(b)) return c2;
        return circle_from_2(b, c);
    }
    ld A2 = A.len2(), B2 = B.len2();
    ld ox = (A2 * B.y - B2 * A.y) / d;
    ld oy = (A.x * B2 - B.x * A2) / d;
    Point o = a + Point(ox, oy);
    return {o, (o - a).len()};
}

/* ===== 1. 最小圆覆盖（Welzl 随机增量算法，期望 O(n)） ===== */
Circle min_enclosing_circle(std::vector<Point> pts) {
    if (pts.empty()) return {{0, 0}, 0};
    std::mt19937 rng((std::uint32_t)std::chrono::steady_clock::now().time_since_epoch().count());
    std::shuffle(pts.begin(), pts.end(), rng);

    Circle c{pts[0], 0};
    int n = (int)pts.size();
    for (int i = 1; i < n; i++) {
        if (c.contains(pts[i])) continue;
        c = {pts[i], 0};
        for (int j = 0; j < i; j++) {
            if (c.contains(pts[j])) continue;
            c = circle_from_2(pts[i], pts[j]);
            for (int k = 0; k < j; k++) {
                if (c.contains(pts[k])) continue;
                c = circle_from_3(pts[i], pts[j], pts[k]);
            }
        }
    }
    return c;
}

/* ===== 2. 平面最近点对（分治 + 按 y 归并，严格 O(n log n)） =====
 * 返回最近两点间的欧氏距离（点数 < 2 返回 0）
 */
ld closest_pair_dist(std::vector<Point> pts) {
    int n = (int)pts.size();
    if (n < 2) return 0.0;
    std::sort(pts.begin(), pts.end(), [](const Point& a, const Point& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });

    std::vector<Point> tmp(n), strip;
    strip.reserve(n);
    ld best2 = 1e300;

    auto solve = [&](auto&& self, int l, int r) -> void {
        if (r - l <= 3) {
            for (int i = l; i < r; i++)
                for (int j = i + 1; j < r; j++)
                    best2 = std::min(best2, (pts[i] - pts[j]).len2());
            std::sort(pts.begin() + l, pts.begin() + r,
                 [](const Point& a, const Point& b) { return a.y < b.y; });
            return;
        }
        int mid = (l + r) >> 1;
        ld mid_x = pts[mid].x;
        self(self, l, mid);
        self(self, mid, r);

        // 按 y 升序归并左右两半
        std::merge(pts.begin() + l, pts.begin() + mid,
              pts.begin() + mid, pts.begin() + r,
              tmp.begin() + l,
              [](const Point& a, const Point& b) { return a.y < b.y; });
        for (int i = l; i < r; i++) pts[i] = tmp[i];

        // 收集距离中线 |x - mid_x|^2 < best2 的点，按 y 有序检查后续点
        strip.clear();
        for (int i = l; i < r; i++) {
            ld dx = pts[i].x - mid_x;
            if (dx * dx < best2) strip.push_back(pts[i]);
        }
        int sz = (int)strip.size();
        for (int i = 0; i < sz; i++) {
            for (int j = i + 1; j < sz; j++) {
                ld dy = strip[j].y - strip[i].y;
                if (dy * dy >= best2) break;  // y 差已超当前最优，立即跳出（至多检查 7 个点）
                best2 = std::min(best2, (strip[i] - strip[j]).len2());
            }
        }
    };

    solve(solve, 0, n);
    return std::sqrt(best2);
}

// 例题：洛谷 P1742 最小圆覆盖
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<Point> pts(n);
    for (int i = 0; i < n; i++) std::cin >> pts[i].x >> pts[i].y;
    Circle c = min_enclosing_circle(pts);
    std::cout << std::fixed << std::setprecision(10) << c.r << '\n' << c.o.x << ' ' << c.o.y << '\n';
    return 0;
}
