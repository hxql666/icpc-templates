/*
 * 计算几何 08：三维几何基础（3D 点/向量、直线、平面、异面直线距离、四面体体积、球面距离）
 * 复杂度：全部操作均为 O(1)
 * 适用场景：区域赛常见的空间解析几何、异面直线最短距离、经纬度球面大圆距离、空间多面体体积
 */
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

using ld = double;
constexpr ld EPS = 1e-9;
const ld PI = std::acosl(-1.0L);

inline int sgn(ld x) { return x < -EPS ? -1 : (x > EPS ? 1 : 0); }

struct Point3 {
    ld x = 0, y = 0, z = 0;
    Point3(ld x = 0, ld y = 0, ld z = 0) : x(x), y(y), z(z) {}

    Point3 operator+(const Point3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Point3 operator-(const Point3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Point3 operator*(ld k) const { return {x * k, y * k, z * k}; }
    Point3 operator/(ld k) const { return {x / k, y / k, z / k}; }

    ld len2() const { return x * x + y * y + z * z; }
    ld len() const { return std::sqrt(len2()); }
    Point3 unit() const { ld l = len(); return l < EPS ? Point3{0, 0, 0} : *this / l; }
};

using Vec3 = Point3;

inline ld dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
// 混合积 (a × b) · c（即 6 倍有向四面体体积）
inline ld mix_prod(const Vec3& a, const Vec3& b, const Vec3& c) { return dot(cross(a, b), c); }

// 1. 空间三角形面积
ld triangle_area3(const Point3& a, const Point3& b, const Point3& c) {
    return cross(b - a, c - a).len() * 0.5;
}

// 2. 四面体有向体积（取 fabs 即无符号体积）
ld tetrahedron_volume(const Point3& a, const Point3& b, const Point3& c, const Point3& d) {
    return std::fabs(mix_prod(b - a, c - a, d - a)) / 6.0;
}

// 3. 空间点 p 到直线 ab 的距离
ld dist_pt_line3(const Point3& p, const Point3& a, const Point3& b) {
    return cross(b - a, p - a).len() / (b - a).len();
}

// 4. 空间点 p 到线段 ab 的最短距离
ld dist_pt_seg3(const Point3& p, const Point3& a, const Point3& b) {
    Vec3 ab = b - a, ap = p - a, bp = p - b;
    if (sgn(ab.len2()) == 0) return ap.len();
    if (sgn(dot(ab, ap)) < 0) return ap.len();
    if (sgn(dot(ab, bp)) > 0) return bp.len();
    return cross(ab, ap).len() / ab.len();
}

// 5. 平面表示（过点 p0，法向量 n）
struct Plane {
    Point3 p0;
    Vec3 n;
    static Plane from_3pts(const Point3& a, const Point3& b, const Point3& c) {
        return {a, cross(b - a, c - a)};
    }
};

// 点 p 到平面的距离
ld dist_pt_plane(const Point3& p, const Plane& pl) {
    return std::fabs(dot(pl.n, p - pl.p0)) / pl.n.len();
}

// 直线 (a -> b) 与平面的交点（若平行返回 false）
bool line_plane_inter(const Point3& a, const Point3& b, const Plane& pl, Point3& out) {
    Vec3 d = b - a;
    ld denom = dot(pl.n, d);
    if (sgn(denom) == 0) return false;
    ld t = dot(pl.n, pl.p0 - a) / denom;
    out = a + d * t;
    return true;
}

// 6. 空间两直线 (a1->a2) 与 (b1->b2) 的最短距离（兼容平行与异面直线！）
ld dist_line_line3(const Point3& a1, const Point3& a2, const Point3& b1, const Point3& b2) {
    Vec3 d1 = a2 - a1, d2 = b2 - b1;
    Vec3 n = cross(d1, d2);
    if (sgn(n.len()) == 0) return dist_pt_line3(a1, b1, b2);  // 两直线平行
    return std::fabs(dot(n, b1 - a1)) / n.len();
}

// 7. 球面坐标（经度 lon、纬度 lat，单位：弧度）转半径为 R 的球面 3D 坐标
Point3 sphere_to_xyz(ld R, ld lat, ld lon) {
    return {R * std::cos(lat) * std::cos(lon), R * std::cos(lat) * std::sin(lon), R * std::sin(lat)};
}

// 球面大圆最短距离（给定球面两点 3D 坐标 p, q 及球半径 R）
ld sphere_great_circle_dist(const Point3& p, const Point3& q, ld R) {
    ld cos_theta = dot(p, q) / (p.len() * q.len());
    cos_theta = std::max((ld)-1.0, std::min((ld)1.0, cos_theta));
    return R * std::acos(cos_theta);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Point3 a1, a2, b1, b2;
    if (!(std::cin >> a1.x >> a1.y >> a1.z >> a2.x >> a2.y >> a2.z
              >> b1.x >> b1.y >> b1.z >> b2.x >> b2.y >> b2.z)) return 0;
    std::cout << std::fixed << std::setprecision(6) << dist_line_line3(a1, a2, b1, b2) << '\n';
    return 0;
}
