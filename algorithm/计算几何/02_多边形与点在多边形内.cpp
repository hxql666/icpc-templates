/*
 * 计算几何 02：多边形基础、点在多边形内判定（任意多边形 O(n) + 凸多边形 O(log n)）、直线切凸多边形
 * 复杂度：
 *   - 面积 / 重心 / 任意简单多边形内点判定（环绕数法）/ 直线切凸包：O(n)
 *   - 凸多边形内点判定（极角二分）：O(log n)
 */
#include <cmath>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;
using ld = double;
constexpr ld EPS = 1e-9;

inline int sgn(ld x) { return x < -EPS ? -1 : (x > EPS ? 1 : 0); }
inline int cmp(ld a, ld b) { return sgn(a - b); }

struct Point {
    ld x = 0, y = 0;
    Point(ld x = 0, ld y = 0) : x(x), y(y) {}
    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(ld k) const { return {x * k, y * k}; }
    Point operator/(ld k) const { return {x / k, y / k}; }
};

inline ld dot(const Point& a, const Point& b) { return a.x * b.x + a.y * b.y; }
inline ld cross(const Point& a, const Point& b) { return a.x * b.y - a.y * b.x; }
inline ld cross(const Point& o, const Point& a, const Point& b) { return cross(a - o, b - o); }

inline bool on_segment(const Point& p, const Point& a, const Point& b) {
    return sgn(cross(a - p, b - p)) == 0 && sgn(dot(a - p, b - p)) <= 0;
}

/* ===== 1. 多边形有向面积（逆时针为正，顺时针为负） ===== */
ld polygon_signed_area(const std::vector<Point>& poly) {
    int n = (int)poly.size();
    ld s = 0;
    for (int i = 0; i < n; i++) {
        s += cross(poly[i], poly[(i + 1) % n]);
    }
    return s * 0.5;
}

// 整数顶点版：返回有向面积的 2 倍（完全精确无浮点误差！）
ll polygon_area2_ll(const std::vector<std::pair<ll, ll>>& poly) {
    int n = (int)poly.size();
    ll s = 0;
    for (int i = 0; i < n; i++) {
        auto [x1, y1] = poly[i];
        auto [x2, y2] = poly[(i + 1) % n];
        s += x1 * y2 - y1 * x2;
    }
    return s;
}

/* ===== 2. 多边形重心（面积非零） ===== */
Point polygon_centroid(const std::vector<Point>& poly) {
    int n = (int)poly.size();
    Point c(0, 0);
    ld area2 = 0;
    for (int i = 0; i < n; i++) {
        const Point& a = poly[i];
        const Point& b = poly[(i + 1) % n];
        ld cr = cross(a, b);
        c = c + (a + b) * cr;
        area2 += cr;
    }
    return c / (3.0 * area2);
}

/* ===== 3. 点在任意简单多边形内判定（环绕数 Winding Number 法） =====
 * 返回值：2 = 严格在内部，1 = 在边界上，0 = 在外部
 */
int point_in_polygon(const Point& p, const std::vector<Point>& poly) {
    int n = (int)poly.size(), wn = 0;
    for (int i = 0; i < n; i++) {
        const Point& a = poly[i];
        const Point& b = poly[(i + 1) % n];
        if (on_segment(p, a, b)) return 1;
        int k = sgn(cross(b - a, p - a));
        int d1 = cmp(a.y, p.y);
        int d2 = cmp(b.y, p.y);
        if (k > 0 && d1 <= 0 && d2 > 0) wn++;
        if (k < 0 && d2 <= 0 && d1 > 0) wn--;
    }
    return wn != 0 ? 2 : 0;
}

/* ===== 4. 点在凸多边形内 O(log n) 判定 =====
 * 前提：hull 为逆时针排列的严格凸包（无连续三点共线），且 hull[0] 为基准点
 * 返回值：2 = 严格在内部，1 = 在边界上，0 = 在外部
 */
int point_in_convex(const Point& p, const std::vector<Point>& hull) {
    int n = (int)hull.size();
    if (n == 0) return 0;
    if (n == 1) return (cmp(p.x, hull[0].x) == 0 && cmp(p.y, hull[0].y) == 0) ? 1 : 0;
    if (n == 2) return on_segment(p, hull[0], hull[1]) ? 1 : 0;

    int c1 = sgn(cross(hull[0], hull[1], p));
    int c2 = sgn(cross(hull[0], hull[n - 1], p));
    if (c1 < 0 || c2 > 0) return 0;  // 落在最外两侧射线之外
    if (c1 == 0) return on_segment(p, hull[0], hull[1]) ? 1 : 0;
    if (c2 == 0) return on_segment(p, hull[0], hull[n - 1]) ? 1 : 0;

    // 二分找满足 cross(hull[0], hull[l], p) >= 0 的最大下标 l (1 <= l <= n - 2)
    int l = 1, r = n - 2;
    while (l < r) {
        int mid = (l + r + 1) >> 1;
        if (sgn(cross(hull[0], hull[mid], p)) >= 0) l = mid;
        else r = mid - 1;
    }
    int c = sgn(cross(hull[l], hull[l + 1], p));
    if (c > 0) return 2;
    if (c == 0) return 1;
    return 0;
}

/* ===== 5. 有向直线 a -> b 切割凸多边形（保留直线左侧及线上部分） =====
 * 复杂度：O(n)
 */
std::vector<Point> cut_convex(const std::vector<Point>& poly, const Point& a, const Point& b) {
    std::vector<Point> res;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) {
        const Point& u = poly[i];
        const Point& v = poly[(i + 1) % n];
        ld cu = cross(a, b, u), cv = cross(a, b, v);
        if (sgn(cu) >= 0) res.push_back(u);
        if (sgn(cu) * sgn(cv) < 0) {
            // 线段 uv 严格跨越直线 ab，按比例求交点
            res.push_back((u * std::fabs(cv) + v * std::fabs(cu)) / (std::fabs(cu) + std::fabs(cv)));
        }
    }
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<Point> poly(n);
    for (int i = 0; i < n; i++) std::cin >> poly[i].x >> poly[i].y;
    std::cout << std::fixed << std::setprecision(6) << std::fabs(polygon_signed_area(poly)) << '\n';
    return 0;
}
