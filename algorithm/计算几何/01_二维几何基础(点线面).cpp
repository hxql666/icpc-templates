/*
 * 计算几何 01：二维几何基础（点、向量、直线、线段、精确极角排序）
 * 精度规范：
 *   - 默认 double + EPS = 1e-9；若题目坐标极大（如 1e9）或要求 1e-12 精度，
 *     只需将 using ld = double 改为 long double 并调整 EPS = 1e-12 即可！
 *   - 极角排序采用半平面划分 + 叉积，避免 atan2 的精度误差与高耗时。
 */
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

using ld = double;
constexpr ld EPS = 1e-9;
const ld PI = std::acosl(-1.0L);

inline int sgn(ld x) { return x < -EPS ? -1 : (x > EPS ? 1 : 0); }
inline int cmp(ld a, ld b) { return sgn(a - b); }

struct Point {
    ld x = 0, y = 0;

    Point() = default;
    Point(ld x, ld y) : x(x), y(y) {}

    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(ld k) const { return {x * k, y * k}; }
    Point operator/(ld k) const { return {x / k, y / k}; }

    bool operator==(const Point& o) const { return cmp(x, o.x) == 0 && cmp(y, o.y) == 0; }
    bool operator<(const Point& o) const {
        int cx = cmp(x, o.x);
        return cx != 0 ? cx < 0 : cmp(y, o.y) < 0;
    }

    ld len2() const { return x * x + y * y; }
    ld len() const { return std::hypot(x, y); }
    Point perp() const { return {-y, x}; }  // 逆时针旋转 90 度
    Point unit() const { ld l = len(); return l < EPS ? Point{0, 0} : *this / l; }
    // 逆时针旋转 rad 弧度
    Point rot(ld rad) const {
        ld c = std::cos(rad), s = std::sin(rad);
        return {x * c - y * s, x * s + y * c};
    }
};

using Vec = Point;

inline ld dot(const Vec& a, const Vec& b) { return a.x * b.x + a.y * b.y; }
inline ld cross(const Vec& a, const Vec& b) { return a.x * b.y - a.y * b.x; }
inline ld cross(const Point& o, const Point& a, const Point& b) { return cross(a - o, b - o); }
inline ld dist(const Point& a, const Point& b) { return (a - b).len(); }

// 向量夹角 [0, PI]
inline ld angle_between(const Vec& a, const Vec& b) {
    ld v = dot(a, b) / (a.len() * b.len());
    v = std::max((ld)-1.0, std::min((ld)1.0, v));
    return std::acos(v);
}

// 精确极角排序比较器（按逆时针方向 [0, 2*PI) 排序，零向量排最前）
// 说明：半平面划分：上半平面（含 x 正半轴）为 0，下半平面（含 x 负半轴）为 1
inline int half_plane_id(const Vec& v) {
    int sy = sgn(v.y);
    if (sy > 0 || (sy == 0 && sgn(v.x) > 0)) return 0;
    return 1;
}
inline bool polar_cmp(const Vec& a, const Vec& b) {
    int ha = half_plane_id(a), hb = half_plane_id(b);
    if (ha != hb) return ha < hb;
    int cr = sgn(cross(a, b));
    if (cr != 0) return cr > 0;
    return cmp(a.len2(), b.len2()) < 0;  // 共线时按模长升序（保证严格弱序）
}

/* ===== 直线（点向式：p + t * v）与线段 ===== */
struct Line {
    Point p;
    Vec v;  // 方向向量

    Line() = default;
    Line(Point p, Vec v) : p(p), v(v) {}
    static Line from_pts(Point a, Point b) { return Line(a, b - a); }
    Point point(ld t) const { return p + v * t; }
};

// 1. 点到直线距离（无符号；去掉 fabs 即有向距离，左侧为正）
ld dist_pt_line(const Point& p, const Line& l) {
    return std::fabs(cross(l.v, p - l.p)) / l.v.len();
}

// 2. 点在直线上的投影点
Point proj_pt_line(const Point& p, const Line& l) {
    return l.p + l.v * (dot(l.v, p - l.p) / l.v.len2());
}

// 3. 点关于直线的对称点
Point reflect_pt_line(const Point& p, const Line& l) {
    Point pr = proj_pt_line(p, l);
    return pr * 2.0 - p;
}

// 4. 点是否在线段 ab 上（含端点）
bool on_segment(const Point& p, const Point& a, const Point& b) {
    return sgn(cross(a - p, b - p)) == 0 && sgn(dot(a - p, b - p)) <= 0;
}

// 5. 点到线段 ab 的最短距离
ld dist_pt_seg(const Point& p, const Point& a, const Point& b) {
    if (a == b) return dist(p, a);
    Vec ab = b - a, ap = p - a, bp = p - b;
    if (sgn(dot(ab, ap)) < 0) return ap.len();
    if (sgn(dot(ab, bp)) > 0) return bp.len();
    return std::fabs(cross(ab, ap)) / ab.len();
}

// 6. 两直线是否平行
bool is_parallel(const Line& l1, const Line& l2) {
    return sgn(cross(l1.v, l2.v)) == 0;
}

// 7. 两非平行直线交点（调用前确保 !is_parallel(l1, l2)）
Point line_inter(const Line& l1, const Line& l2) {
    ld t = cross(l2.v, l1.p - l2.p) / cross(l1.v, l2.v);
    return l1.p + l1.v * t;
}

// 8. 线段规范相交判定（交点唯一且严格在两线段内部，不含端点与共线）
bool seg_proper_inter(const Point& a1, const Point& a2, const Point& b1, const Point& b2) {
    int c1 = sgn(cross(a2 - a1, b1 - a1));
    int c2 = sgn(cross(a2 - a1, b2 - a1));
    int c3 = sgn(cross(b2 - b1, a1 - b1));
    int c4 = sgn(cross(b2 - b1, a2 - b1));
    return c1 * c2 < 0 && c3 * c4 < 0;
}

// 9. 线段一般相交判定（含端点接触与共线重叠）
bool seg_inter(const Point& a1, const Point& a2, const Point& b1, const Point& b2) {
    if (seg_proper_inter(a1, a2, b1, b2)) return true;
    return on_segment(a1, b1, b2) || on_segment(a2, b1, b2)
        || on_segment(b1, a1, a2) || on_segment(b2, a1, a2);
}

// 10. 两线段间的最短距离
ld dist_seg_seg(const Point& a1, const Point& a2, const Point& b1, const Point& b2) {
    if (seg_inter(a1, a2, b1, b2)) return 0.0;
    return std::min({dist_pt_seg(a1, b1, b2), dist_pt_seg(a2, b1, b2),
                dist_pt_seg(b1, a1, a2), dist_pt_seg(b2, a1, a2)});
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Point a1, a2, b1, b2;
    if (!(std::cin >> a1.x >> a1.y >> a2.x >> a2.y >> b1.x >> b1.y >> b2.x >> b2.y)) return 0;
    std::cout << std::fixed << std::setprecision(6) << dist_seg_seg(a1, a2, b1, b2) << '\n';
    return 0;
}
