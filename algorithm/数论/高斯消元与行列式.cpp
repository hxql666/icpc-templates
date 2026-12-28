/*
 * 高斯消元与行列式求值全家桶：
 *   1. 浮点高斯消元（解 n 元线性方程组）：O(n^3)
 *   2. 素数模高斯消元：O(n^3)
 *   3. 异或方程组高斯消元（bitset 压位优化）：O(n^3 / 64)，n <= 1000 毫秒级！
 *   4. 任意模数行列式求值（辗转相除消元，无需模数为素数！）：O(n^3 + n^2 log mod)
 * 关键修复：统一使用 cin/cout 与 fixed << setprecision，修复旧版 sync_with_stdio(false) 下混用 printf 的 Bug
 */
#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <vector>

using ll = long long;
constexpr double EPS = 1e-9;

ll qpow(ll a, ll b, ll mod) {
    ll res = 1;
    a = (a % mod + mod) % mod;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

/* ===== 1. 浮点高斯消元 =====
 * a 为 n x (n + 1) 增广矩阵；返回：0 唯一解 / 1 无穷多解 / -1 无解
 */
int gauss_double(std::vector<std::vector<double>> a, std::vector<double>& ans) {
    int n = (int)a.size(), r = 0;
    for (int c = 0; c < n; c++) {
        int piv = r;
        for (int i = r; i < n; i++) {
            if (std::fabs(a[i][c]) > std::fabs(a[piv][c])) piv = i;
        }
        if (std::fabs(a[piv][c]) < EPS) continue;
        std::swap(a[piv], a[r]);
        double inv = 1.0 / a[r][c];
        for (int j = c; j <= n; j++) a[r][j] *= inv;
        for (int i = 0; i < n; i++) {
            if (i != r && std::fabs(a[i][c]) > EPS) {
                double fac = a[i][c];
                for (int j = c; j <= n; j++) a[i][j] -= fac * a[r][j];
            }
        }
        r++;
    }
    if (r < n) {
        for (int i = r; i < n; i++) {
            if (std::fabs(a[i][n]) > EPS) return -1;
        }
        return 1;
    }
    ans.resize(n);
    for (int i = 0; i < n; i++) ans[i] = a[i][n];
    return 0;
}

/* ===== 2. 素数模高斯消元 ===== */
int gauss_mod(std::vector<std::vector<ll>> a, ll mod, std::vector<ll>& ans) {
    int n = (int)a.size(), r = 0;
    for (int c = 0; c < n; c++) {
        int piv = -1;
        for (int i = r; i < n; i++) {
            if (a[i][c] % mod != 0) { piv = i; break; }
        }
        if (piv == -1) continue;
        std::swap(a[piv], a[r]);
        ll inv = qpow(a[r][c], mod - 2, mod);
        for (int j = c; j <= n; j++) a[r][j] = (a[r][j] % mod + mod) * inv % mod;
        for (int i = 0; i < n; i++) {
            if (i != r && a[i][c]) {
                ll fac = a[i][c] % mod;
                for (int j = c; j <= n; j++) {
                    a[i][j] = (a[i][j] - fac * a[r][j]) % mod;
                    if (a[i][j] < 0) a[i][j] += mod;
                }
            }
        }
        r++;
    }
    if (r < n) {
        for (int i = r; i < n; i++) {
            if (a[i][n] % mod != 0) return -1;
        }
        return 1;
    }
    ans.resize(n);
    for (int i = 0; i < n; i++) ans[i] = a[i][n];
    return 0;
}

/* ===== 3. 异或高斯消元（bitset 压位优化 O(n^3 / 64)） =====
 * m 个方程、n 个未知数，a[i] 的第 0..n-1 位为系数，第 n 位为右端常数
 * 返回：-1 无解；>= 0 表示自由元个数（0 为唯一解），同时给出其中一组特解 ans[0..n-1]
 */
template <std::size_t MAXM = 1005>
int gauss_xor(int m, int n, std::vector<std::bitset<MAXM>> a, std::vector<int>& ans) {
    std::vector<int> piv_col;
    int r = 0;
    for (int c = 0; c < n && r < m; c++) {
        int piv = -1;
        for (int i = r; i < m; i++) {
            if (a[i].test(c)) { piv = i; break; }
        }
        if (piv == -1) continue;
        std::swap(a[piv], a[r]);
        for (int i = 0; i < m; i++) {
            if (i != r && a[i].test(c)) a[i] ^= a[r];
        }
        piv_col.push_back(c);
        r++;
    }
    for (int i = r; i < m; i++) {
        if (a[i].test(n)) return -1;  // 0 == 1，无解
    }
    ans.assign(n, 0);
    for (int i = 0; i < r; i++) ans[piv_col[i]] = a[i].test(n) ? 1 : 0;
    return n - r;  // 自由元个数（解总数为 2^(n - r)）
}

/* ===== 4. 任意模数行列式求值（辗转相除消元，不要求 mod 为素数！） ===== */
ll det_any_mod(std::vector<std::vector<ll>> a, ll mod) {
    int n = (int)a.size();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = (a[i][j] % mod + mod) % mod;

    ll res = 1;
    int sign = 1;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            while (a[j][i] != 0) {
                ll q = a[i][i] / a[j][i];
                if (q != 0) {
                    for (int k = i; k < n; k++) {
                        a[i][k] = (a[i][k] - q * a[j][k]) % mod;
                        if (a[i][k] < 0) a[i][k] += mod;
                    }
                }
                std::swap(a[i], a[j]);
                sign = -sign;
            }
        }
        if (a[i][i] == 0) return 0;
        res = res * a[i][i] % mod;
    }
    if (sign < 0) res = (mod - res) % mod;
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::vector<double>> a(n, std::vector<double>(n + 1));
    for (int i = 0; i < n; i++)
        for (int j = 0; j <= n; j++) std::cin >> a[i][j];

    std::vector<double> ans;
    int st = gauss_double(a, ans);
    if (st != 0) {
        std::cout << "No Solution\n";
    } else {
        std::cout << std::fixed << std::setprecision(2);
        for (double x : ans) std::cout << x << '\n';
    }
    return 0;
}
