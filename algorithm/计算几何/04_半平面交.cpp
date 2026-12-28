/*
 * 计算几何 04：半平面交（Half-Plane Intersection，双端队列增量法）
 * 复杂度：O(n log n)
 * 约定：有向直线 DirLine(p, v) 代表该直线「左侧」（含边界，即 cross(v, q - p) >= 0）的半平面
 * 关键细节：
 *   1. 使用半平面划分 + 叉积进行精确极角排序（替代易误差的 atan2）；同向平行时保留最靠左（最紧）的一条
 *   2. 若题目交集可能无界，请预先加入 4 条大包围盒边界半平面（如 [-1e9, 1e9]^2）
 *   3. 应用：求多边形的核（直接将逆时针边作为半平面求交）、线性规划二维可行域、可见区域面积
 */
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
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
};

inline ld cross(const Point& a, const Point& b) { return a.x * b.y - a.y * b.x; }

struct DirLine {
    Point p, v;  // 过点 p，方向向量 v（非零），有效区域在其左侧

    DirLine() = default;
    DirLine(Point p, Point v) : p(p), v(v) {}
    static DirLine from_pts(Point a, Point b) { return DirLine(a, b - a); }

    // 点 q 是否严格在直线左侧
    bool on_left(const Point& q) const { return sgn(cross(v, q - p)) > 0; }
    // 点 q 是否严格在直线右侧（即不在该半平面内）
    bool on_right(const Point& q) const { return sgn(cross(v, q - p)) < 0; }
};

inline int half_id(const Point& v) {
    int sy = sgn(v.y);
    return (sy > 0 || (sy == 0 && sgn(v.x) > 0)) ? 0 : 1;
}

inline Point line_inter(const DirLine& a, const DirLine& b) {
    ld t = cross(b.v, a.p - b.p) / cross(a.v, b.v);
    return a.p + a.v * t;
}

// 半平面交：返回逆时针排列的凸多边形顶点；若交集为空或面积为 0（退化），返回空 vector
// 若需支持退化为线段/单点的可行性判定，可将 <= 改为 < 并检查交点是否满足所有半平面
std::vector<Point> half_plane_inter(std::vector<DirLine> lines) {
    // 1. 按方向极角逆时针排序；若同向平行，更靠左（限制更严格）的排在前面
    std::sort(lines.begin(), lines.end(), [](const DirLine& a, const DirLine& b) {
        int ha = half_id(a.v), hb = half_id(b.v);
        if (ha != hb) return ha < hb;
        int cr = sgn(cross(a.v, b.v));
        if (cr != 0) return cr > 0;
        return b.on_left(a.p);  // a.p 在 b 左侧 => a 更紧 => a 排前面
    });

    // 2. 同向平行半平面去重，仅保留最紧的第一条
    std::vector<DirLine> uniq;
    uniq.reserve(lines.size());
    for (const auto& l : lines) {
        if (!uniq.empty() && half_id(uniq.back().v) == half_id(l.v)
            && sgn(cross(uniq.back().v, l.v)) == 0) {
            continue;
        }
        uniq.push_back(l);
    }

    int m = (int)uniq.size();
    std::vector<DirLine> q(m + 5);
    std::vector<Point> pt(m + 5);  // pt[i] 为 q[i] 与 q[i + 1] 的交点
    int hd = 0, tl = 0;

    for (const auto& cur : uniq) {
        // 必须先弹队尾，再弹队首！
        while (tl - hd >= 2 && !cur.on_left(pt[tl - 2])) tl--;
        while (tl - hd >= 2 && !cur.on_left(pt[hd])) hd++;

        // 若新直线与队尾直线反向平行（夹角恰好 PI），交集要么为空，要么为无界条带
        // 提前返回空防止后续 line_inter 除以 0（求无界半平面交请预先加包围盒）
        if (tl - hd >= 1 && sgn(cross(q[tl - 1].v, cur.v)) == 0) return {};

        q[tl++] = cur;
        if (tl - hd >= 2) {
            pt[tl - 2] = line_inter(q[tl - 2], q[tl - 1]);
        }
    }

    // 用队首半平面最后一次裁剪队尾
    while (tl - hd >= 2 && !q[hd].on_left(pt[tl - 2])) tl--;
    if (tl - hd < 3) return {};
    if (sgn(cross(q[tl - 1].v, q[hd].v)) == 0) return {};

    pt[tl - 1] = line_inter(q[tl - 1], q[hd]);
    std::vector<Point> poly;
    poly.reserve(tl - hd);
    for (int i = hd; i < tl; i++) poly.push_back(pt[i]);
    return poly;
}

ld polygon_area(const std::vector<Point>& poly) {
    ld s = 0;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) s += cross(poly[i], poly[(i + 1) % n]);
    return std::fabs(s) * 0.5;
}

// 例题：洛谷 P4196 【模板】半平面交（求多个凸多边形的交面积）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<DirLine> lines;
    for (int i = 0; i < n; i++) {
        int m;
        std::cin >> m;
        std::vector<Point> p(m);
        for (int j = 0; j < m; j++) std::cin >> p[j].x >> p[j].y;
        for (int j = 0; j < m; j++) {
            lines.push_back(DirLine::from_pts(p[j], p[(j + 1) % m]));
        }
    }
    auto res = half_plane_inter(lines);
    std::cout << std::fixed << std::setprecision(3) << polygon_area(res) << '\n';
    return 0;
}
