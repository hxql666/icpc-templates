/*
 * 计算几何 05：圆相关计算全家桶
 * 包含：
 *   1. 直线与圆交点
 *   2. 两圆位置关系与交点
 *   3. 点到圆的切点（切线）
 *   4. 两圆公切线（外公切线 + 内公切线，返回所有切点对）
 *   5. 两圆交面积
 *   6. 圆与任意简单多边形相交面积（有向三角形拆解 + 中点法，统一无死角！）
 */
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using ld = double;
constexpr ld EPS = 1e-9;
const ld PI = std::acosl(-1.0L);

inline int sgn(ld x) { return x < -EPS ? -1 : (x > EPS ? 1 : 0); }
inline int cmp(ld a, ld b) { return sgn(a - b); }

struct Point {
    ld x = 0, y = 0;
    Point(ld x = 0, ld y = 0) : x(x), y(y) {}
    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(ld k) const { return {x * k, y * k}; }
    Point operator/(ld k) const { return {x / k, y / k}; }
    ld len2() const { return x * x + y * y; }
    ld len() const { return std::hypot(x, y); }
    Point unit() const { ld l = len(); return l < EPS ? Point{0, 0} : *this / l; }
    Point rot(ld rad) const {
        ld c = std::cos(rad), s = std::sin(rad);
        return {x * c - y * s, x * s + y * c};
    }
};

inline ld dot(const Point& a, const Point& b) { return a.x * b.x + a.y * b.y; }
inline ld cross(const Point& a, const Point& b) { return a.x * b.y - a.y * b.x; }

struct Circle {
    Point o;
    ld r = 0;
    Circle(Point o = {}, ld r = 0) : o(o), r(r) {}
    Point point(ld ang) const { return {o.x + r * std::cos(ang), o.y + r * std::sin(ang)}; }
};

/* ===== 1. 直线 ab 与圆 c 的交点（返回 0/1/2 个交点） ===== */
std::vector<Point> line_circle_inter(const Point& a, const Point& b, const Circle& c) {
    Point d = b - a;
    Point proj = a + d * (dot(c.o - a, d) / d.len2());
    ld dist2 = (proj - c.o).len2();
    int st = cmp(dist2, c.r * c.r);
    if (st > 0) return {};
    if (st == 0) return {proj};
    ld h = std::sqrt(std::max((ld)0.0, c.r * c.r - dist2));
    Point u = d.unit() * h;
    return {proj - u, proj + u};
}

/* ===== 2. 两圆交点（返回 0/1/2 个交点；重合返回空） ===== */
std::vector<Point> circle_circle_inter(const Circle& c1, const Circle& c2) {
    Point v = c2.o - c1.o;
    ld d = v.len();
    if (sgn(d) == 0) return {};  // 同心（含重合）
    if (cmp(d, c1.r + c2.r) > 0 || cmp(d, std::fabs(c1.r - c2.r)) < 0) return {};
    ld a = (c1.r * c1.r - c2.r * c2.r + d * d) / (2.0 * d);
    ld h2 = c1.r * c1.r - a * a;
    Point mid = c1.o + v * (a / d);
    if (sgn(h2) <= 0) return {mid};  // 外切或内切
    ld h = std::sqrt(h2);
    Point perp(-v.y / d * h, v.x / d * h);
    return {mid + perp, mid - perp};
}

/* ===== 3. 点 p 到圆 c 的切点（返回 0/1/2 个切点） ===== */
std::vector<Point> point_circle_tangents(const Point& p, const Circle& c) {
    Point v = c.o - p;
    ld d2 = v.len2(), r2 = c.r * c.r;
    int st = cmp(d2, r2);
    if (st < 0) return {};       // 点在圆内
    if (st == 0) return {p};     // 点在圆上
    ld d = std::sqrt(d2);
    ld cos_a = c.r / d;
    ld sin_a = std::sqrt(std::max((ld)0.0, 1.0 - cos_a * cos_a));
    Point u = (p - c.o) / d;
    Point t1 = c.o + Point(u.x * cos_a - u.y * sin_a, u.x * sin_a + u.y * cos_a) * c.r;
    Point t2 = c.o + Point(u.x * cos_a + u.y * sin_a, -u.x * sin_a + u.y * cos_a) * c.r;
    return {t1, t2};
}

/* ===== 4. 两圆公切线（返回每条公切线在 c1、c2 上的切点对） ===== */
std::vector<std::pair<Point, Point>> circle_tangents(Circle c1, Circle c2) {
    std::vector<std::pair<Point, Point>> res;
    bool swapped = false;
    if (c1.r < c2.r) std::swap(c1, c2), swapped = true;

    ld d2 = (c2.o - c1.o).len2();
    ld d = std::sqrt(d2);
    ld rdiff = c1.r - c2.r, rsum = c1.r + c2.r;
    if (cmp(d, rdiff) < 0) return res;  // 内含，无公切线
    if (sgn(d) == 0 && cmp(c1.r, c2.r) == 0) return res;  // 重合，无穷条

    ld base = std::atan2(c2.o.y - c1.o.y, c2.o.x - c1.o.x);
    auto add_pair = [&](Point p1, Point p2) {
        if (swapped) std::swap(p1, p2);
        res.push_back({p1, p2});
    };

    if (cmp(d, rdiff) == 0) {  // 内切：1 条公切线
        add_pair(c1.point(base), c2.point(base));
        return res;
    }

    // 2 条外公切线
    ld ang = std::acos(std::max((ld)-1.0, std::min((ld)1.0, rdiff / d)));
    add_pair(c1.point(base + ang), c2.point(base + ang));
    add_pair(c1.point(base - ang), c2.point(base - ang));

    // 内公切线
    if (cmp(d, rsum) == 0) {  // 外切：1 条内公切线
        add_pair(c1.point(base), c2.point(base + PI));
    } else if (cmp(d, rsum) > 0) {  // 相离：2 条内公切线
        ld ang2 = std::acos(std::max((ld)-1.0, std::min((ld)1.0, rsum / d)));
        add_pair(c1.point(base + ang2), c2.point(base + ang2 + PI));
        add_pair(c1.point(base - ang2), c2.point(base - ang2 + PI));
    }
    return res;
}

/* ===== 5. 两圆相交面积 ===== */
ld circle_circle_inter_area(const Circle& c1, const Circle& c2) {
    ld d = (c2.o - c1.o).len();
    if (cmp(d, c1.r + c2.r) >= 0) return 0.0;
    if (cmp(d + std::min(c1.r, c2.r), std::max(c1.r, c2.r)) <= 0) {
        ld mn = std::min(c1.r, c2.r);
        return PI * mn * mn;
    }
    auto sector_minus_tri = [&](ld r1, ld r2) {
        ld cos_a = (r1 * r1 + d * d - r2 * r2) / (2.0 * r1 * d);
        cos_a = std::max((ld)-1.0, std::min((ld)1.0, cos_a));
        ld a = std::acos(cos_a);
        return r1 * r1 * (a - std::sin(a) * cos_a);
    };
    return sector_minus_tri(c1.r, c2.r) + sector_minus_tri(c2.r, c1.r);
}

/* ===== 6. 圆与任意简单多边形相交面积（O(n)） ===== */
// 辅助：圆心在原点、半径 r 的圆与有向三角形 (O, a, b) 的有向交面积
ld signed_tri_circle_area(const Point& a, const Point& b, ld r) {
    if (sgn(cross(a, b)) == 0) return 0.0;
    Point d = b - a;
    ld A = d.len2(), B = 2.0 * dot(a, d), C = a.len2() - r * r;
    ld delta = B * B - 4.0 * A * C;

    std::vector<Point> pts;
    pts.push_back(a);
    if (sgn(delta) > 0) {
        ld sq = std::sqrt(delta);
        ld t1 = (-B - sq) / (2.0 * A);
        ld t2 = (-B + sq) / (2.0 * A);
        if (cmp(t1, 0) > 0 && cmp(t1, 1) < 0) pts.push_back(a + d * t1);
        if (cmp(t2, 0) > 0 && cmp(t2, 1) < 0) pts.push_back(a + d * t2);
    }
    pts.push_back(b);

    ld ans = 0;
    for (std::size_t i = 0; i + 1 < pts.size(); i++) {
        const Point& u = pts[i];
        const Point& v = pts[i + 1];
        Point mid = (u + v) * 0.5;
        if (cmp(mid.len2(), r * r) <= 0) {
            // 该小段完全在圆内：直接累加有向三角形面积
            ans += 0.5 * cross(u, v);
        } else {
            // 该小段完全在圆外：累加有向扇形面积
            ans += 0.5 * r * r * std::atan2(cross(u, v), dot(u, v));
        }
    }
    return ans;
}

ld circle_polygon_inter_area(const Circle& c, const std::vector<Point>& poly) {
    int n = (int)poly.size();
    ld ans = 0;
    for (int i = 0; i < n; i++) {
        ans += signed_tri_circle_area(poly[i] - c.o, poly[(i + 1) % n] - c.o, c.r);
    }
    return std::fabs(ans);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Circle c1, c2;
    if (!(std::cin >> c1.o.x >> c1.o.y >> c1.r >> c2.o.x >> c2.o.y >> c2.r)) return 0;
    std::cout << std::fixed << std::setprecision(6) << circle_circle_inter_area(c1, c2) << '\n';
    return 0;
}
