/*
 * 计算几何 03：二维凸包（Andrew 算法）、旋转卡壳（直径 / 宽度 / 最小面积外接矩形）、闵可夫斯基和
 * 复杂度：
 *   - 凸包：O(n log n)
 *   - 旋转卡壳：O(n)
 *   - 闵可夫斯基和（合并两个凸包）：O(n + m)
 * 实用技巧：
 *   - 求两个凸多边形 A, B 之间的最短距离 / 是否相交：
 *     令 C = minkowski_sum(A, -B)（将 B 中所有点取反），则原问题等价于判断原点 (0,0) 到凸包 C 的最短距离！
 */
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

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
    bool operator==(const Point& o) const { return cmp(x, o.x) == 0 && cmp(y, o.y) == 0; }
    bool operator<(const Point& o) const {
        int cx = cmp(x, o.x);
        return cx != 0 ? cx < 0 : cmp(y, o.y) < 0;
    }
    ld len2() const { return x * x + y * y; }
    ld len() const { return std::hypot(x, y); }
};

inline ld dot(const Point& a, const Point& b) { return a.x * b.x + a.y * b.y; }
inline ld cross(const Point& a, const Point& b) { return a.x * b.y - a.y * b.x; }
inline ld cross(const Point& o, const Point& a, const Point& b) { return cross(a - o, b - o); }

/* ===== 1. Andrew 算法求二维凸包（逆时针顺序） =====
 * keep_collinear = false：去掉凸包边上的共线点（默认推荐，满足严格凸性）
 * keep_collinear = true ：保留凸包边上的所有共线点（注意全共线点集需特判）
 */
std::vector<Point> convex_hull(std::vector<Point> pts, bool keep_collinear = false) {
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    int n = (int)pts.size();
    if (n <= 1) return pts;

    auto bad = [&](const Point& a, const Point& b, const Point& c) {
        int cr = sgn(cross(a, b, c));
        return keep_collinear ? (cr < 0) : (cr <= 0);
    };

    std::vector<Point> h;
    h.reserve(2 * n);
    // 下凸壳
    for (int i = 0; i < n; i++) {
        while (h.size() >= 2 && bad(h[h.size() - 2], h.back(), pts[i])) h.pop_back();
        h.push_back(pts[i]);
    }
    // 若所有点共线且保留共线点，直接返回下凸壳避免重复
    if (keep_collinear && (int)h.size() == n) return h;
    // 上凸壳
    std::size_t lower_sz = h.size();
    for (int i = n - 2; i >= 0; i--) {
        while (h.size() > lower_sz && bad(h[h.size() - 2], h.back(), pts[i])) h.pop_back();
        h.push_back(pts[i]);
    }
    h.pop_back();  // 移除与起点重复的最后一个点
    return h;
}

/* ===== 2. 旋转卡壳：求凸包直径的平方（平面最远点对，O(n)） =====
 * 要求 h 为严格逆时针凸包
 */
ld convex_diameter2(const std::vector<Point>& h) {
    int n = (int)h.size();
    if (n <= 1) return 0.0;
    if (n == 2) return (h[0] - h[1]).len2();

    ld ans = 0;
    for (int i = 0, j = 1; i < n; i++) {
        const Point& a = h[i];
        const Point& b = h[(i + 1) % n];
        while (cmp(cross(a, b, h[(j + 1) % n]), cross(a, b, h[j])) > 0) {
            j = (j + 1) % n;
        }
        ans = std::max(ans, (h[j] - a).len2());
        ans = std::max(ans, (h[j] - b).len2());
    }
    return ans;
}

/* ===== 3. 旋转卡壳：求凸包最小宽度（两条平行切线间最小距离，O(n)） ===== */
ld convex_width(const std::vector<Point>& h) {
    int n = (int)h.size();
    if (n <= 2) return 0.0;
    ld ans = 1e100;
    for (int i = 0, j = 1; i < n; i++) {
        const Point& a = h[i];
        const Point& b = h[(i + 1) % n];
        while (cmp(cross(a, b, h[(j + 1) % n]), cross(a, b, h[j])) > 0) {
            j = (j + 1) % n;
        }
        ans = std::min(ans, std::fabs(cross(a, b, h[j])) / (b - a).len());
    }
    return ans;
}

/* ===== 4. 旋转卡壳：求最小面积外接矩形（返回最小面积与 4 个逆时针顶点，O(n)） ===== */
std::pair<ld, std::array<Point, 4>> min_area_bounding_rect(const std::vector<Point>& h) {
    int n = (int)h.size();
    std::array<Point, 4> best_rect{};
    if (n <= 2) return {0.0, best_rect};

    ld best_area = 1e100;
    int top = 1, right = 1, left = 1;
    for (int i = 0; i < n; i++) {
        const Point& a = h[i];
        const Point& b = h[(i + 1) % n];
        Point dir = b - a;
        ld d2 = dir.len2();

        // 对踵点（最大垂直高度）
        while (cmp(cross(dir, h[(top + 1) % n] - a), cross(dir, h[top] - a)) >= 0) {
            top = (top + 1) % n;
        }
        // 沿 dir 正方向最远点（右切点）
        while (cmp(dot(dir, h[(right + 1) % n] - a), dot(dir, h[right] - a)) >= 0) {
            right = (right + 1) % n;
        }
        // 第一条边时 left 必须先越过 top，才能单调找到左切点
        if (i == 0) left = top;
        // 沿 dir 反方向最远点（左切点）
        while (cmp(dot(dir, h[(left + 1) % n] - a), dot(dir, h[left] - a)) <= 0) {
            left = (left + 1) % n;
        }

        ld height = cross(dir, h[top] - a) / std::sqrt(d2);
        ld r_proj = dot(dir, h[right] - a) / d2;
        ld l_proj = dot(dir, h[left] - a) / d2;
        ld width = (r_proj - l_proj) * std::sqrt(d2);
        ld area = width * height;
        if (area < best_area) {
            best_area = area;
            Point u_dir = dir / std::sqrt(d2);
            Point u_perp(-u_dir.y, u_dir.x);
            Point p0 = a + dir * l_proj;
            Point p1 = a + dir * r_proj;
            Point p2 = p1 + u_perp * height;
            Point p3 = p0 + u_perp * height;
            best_rect = {p0, p1, p2, p3};
        }
    }
    return {best_area, best_rect};
}

/* ===== 5. 闵可夫斯基和（Minkowski Sum，O(n + m)） =====
 * 输入：两个逆时针凸包 A, B（非空），返回凸包 { a + b | a in A, b in B }（已去共线点）
 */
std::vector<Point> minkowski_sum(std::vector<Point> A, std::vector<Point> B) {
    auto reorder = [](std::vector<Point>& P) {
        int pos = 0;
        for (int i = 1; i < (int)P.size(); i++) {
            if (cmp(P[i].y, P[pos].y) < 0 ||
                (cmp(P[i].y, P[pos].y) == 0 && cmp(P[i].x, P[pos].x) < 0)) {
                pos = i;
            }
        }
        std::rotate(P.begin(), P.begin() + pos, P.end());
    };
    reorder(A);
    reorder(B);

    int n = (int)A.size(), m = (int)B.size();
    std::vector<Point> ea(n), eb(m);
    for (int i = 0; i < n; i++) ea[i] = A[(i + 1) % n] - A[i];
    for (int i = 0; i < m; i++) eb[i] = B[(i + 1) % m] - B[i];

    std::vector<Point> res;
    res.reserve(n + m + 1);
    Point cur = A[0] + B[0];
    res.push_back(cur);

    int i = 0, j = 0;
    while (i < n && j < m) {
        if (sgn(cross(ea[i], eb[j])) >= 0) cur = cur + ea[i++];
        else cur = cur + eb[j++];
        res.push_back(cur);
    }
    while (i < n) cur = cur + ea[i++], res.push_back(cur);
    while (j < m) cur = cur + eb[j++], res.push_back(cur);
    res.pop_back();  // 最后一个点回到起点 A[0] + B[0]

    // 清理可能合并产生的共线顶点
    return convex_hull(res, false);
}

// 例题：洛谷 P2742 二维凸包周长 + 最远点对
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<Point> pts(n);
    for (int i = 0; i < n; i++) std::cin >> pts[i].x >> pts[i].y;
    auto h = convex_hull(pts, false);
    ld peri = 0;
    for (std::size_t i = 0; i < h.size(); i++) {
        peri += (h[(i + 1) % h.size()] - h[i]).len();
    }
    std::cout << std::fixed << std::setprecision(2) << peri << '\n';
    return 0;
}
