/*
 * FFT 快速傅里叶变换（预处理单位根消除漂移误差 + 三次变两次优化）
 * 复杂度：O(n log n)
 * 关键修复与优化：
 *   1. 修复旧版 inv 参数注释 (-1) 与实际判断 (0/1) 矛盾的隐患，统一改为 bool invert
 *   2. 使用预处理单位根表替代内层连乘 w = w * wn，彻底消除浮点累积误差
 *   3. 三次变两次优化（把 A 放实部、B 放虚部做一次 DFT 平方再 IDFT），速度提升 33%！
 * 注意：若系数极大导致 n * max(A,B)^2 > 1e14（逼近 double 53 位精度），请改用 NTT 或拆系数 FFT。
 */
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

using ll = long long;
const double PI = std::acos(-1.0);

struct Complex {
    double x, y;
    Complex(double x = 0, double y = 0) : x(x), y(y) {}
    Complex operator+(const Complex& o) const { return {x + o.x, y + o.y}; }
    Complex operator-(const Complex& o) const { return {x - o.x, y - o.y}; }
    Complex operator*(const Complex& o) const { return {x * o.x - y * o.y, x * o.y + y * o.x}; }
};

void fft(std::vector<Complex>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }

    // 预处理当前长度所需单位根（每次从长双精度直接算，无连乘误差）
    std::vector<Complex> roots(n);
    for (int len = 1; len < n; len <<= 1) {
        long double ang = (invert ? -1.0L : 1.0L) * std::acosl(-1.0L) / len;
        for (int j = 0; j < len; j++) {
            roots[len + j] = Complex((double)std::cosl(ang * j), (double)std::sinl(ang * j));
        }
    }

    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; j++) {
                Complex u = a[i + j];
                Complex v = a[i + j + len] * roots[len + j];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
    if (invert) {
        double inv_n = 1.0 / n;
        for (auto& c : a) c.x *= inv_n, c.y *= inv_n;
    }
}

// 整数多项式卷积（三次变两次优化）
std::vector<ll> multiply(const std::vector<int>& a, const std::vector<int>& b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;

    std::vector<Complex> p(n);
    for (std::size_t i = 0; i < a.size(); i++) p[i].x = a[i];
    for (std::size_t i = 0; i < b.size(); i++) p[i].y = b[i];

    // P = A + iB => P^2 = (A^2 - B^2) + i * (2AB)
    fft(p, false);
    for (int i = 0; i < n; i++) p[i] = p[i] * p[i];
    fft(p, true);

    std::vector<ll> res(need);
    for (int i = 0; i < need; i++) res[i] = std::llround(p[i].y * 0.5);
    return res;
}

// 例题：洛谷 P3803 【模板】多项式乘法（FFT）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<int> a(n + 1), b(m + 1);
    for (int i = 0; i <= n; i++) std::cin >> a[i];
    for (int i = 0; i <= m; i++) std::cin >> b[i];
    auto c = multiply(a, b);
    for (std::size_t i = 0; i < c.size(); i++) std::cout << c[i] << " \n"[i + 1 == c.size()];
    return 0;
}
