/*
 * NTT 快速数论变换（模 998244353，原根 g = 3）
 * 复杂度：O(n log n)
 * 关键修复与优化：
 *   1. 修复旧版 inv 参数注释 (-1) 与实际判断 (0/1) 矛盾的隐患，统一改为 bool invert
 *   2. 缓存预处理旋转因子表 roots，用 32 位 int 运算加减免取模，常数比旧版快 2~3 倍！
 * 常用 NTT 素数：
 *   - 998244353 = 119 * 2^23 + 1, 原根 g = 3
 *   - 1004535809 = 479 * 2^21 + 1, 原根 g = 3
 *   - 469762049 = 7 * 2^26 + 1, 原根 g = 3
 */
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

using ll = long long;
constexpr int MOD = 998244353;
constexpr int PRIMITIVE_ROOT = 3;

int qpow(ll a, ll b) {
    ll res = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return (int)res;
}

namespace NTT {
    std::vector<int> rev, roots = {0, 1};

    void ensure_base(int n) {
        if ((int)rev.size() != n) {
            int k = __builtin_ctz(n) - 1;
            rev.assign(n, 0);
            for (int i = 0; i < n; i++) {
                rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << k);
            }
        }
        if ((int)roots.size() < n) {
            int k = __builtin_ctz((int)roots.size());
            roots.resize(n);
            while ((1 << k) < n) {
                int wlen = qpow(PRIMITIVE_ROOT, (MOD - 1) >> (k + 1));
                for (int i = 1 << (k - 1); i < (1 << k); i++) {
                    roots[2 * i] = roots[i];
                    roots[2 * i + 1] = (int)(1LL * roots[i] * wlen % MOD);
                }
                k++;
            }
        }
    }

    void dft(std::vector<int>& a, bool invert) {
        int n = (int)a.size();
        ensure_base(n);
        if (invert) std::reverse(a.begin() + 1, a.end());
        for (int i = 0; i < n; i++) {
            if (i < rev[i]) std::swap(a[i], a[rev[i]]);
        }
        for (int len = 1; len < n; len <<= 1) {
            for (int i = 0; i < n; i += (len << 1)) {
                for (int j = 0; j < len; j++) {
                    int u = a[i + j];
                    int v = (int)(1LL * a[i + j + len] * roots[len + j] % MOD);
                    a[i + j] = u + v >= MOD ? u + v - MOD : u + v;
                    a[i + j + len] = u - v < 0 ? u - v + MOD : u - v;
                }
            }
        }
        if (invert) {
            int inv_n = qpow(n, MOD - 2);
            for (int& x : a) x = (int)(1LL * x * inv_n % MOD);
        }
    }

    std::vector<int> multiply(std::vector<int> a, std::vector<int> b) {
        if (a.empty() || b.empty()) return {};
        int need = (int)a.size() + (int)b.size() - 1;
        // 极短多项式直接暴力卷积更快
        if (std::min(a.size(), b.size()) <= 32) {
            std::vector<int> res(need, 0);
            for (std::size_t i = 0; i < a.size(); i++)
                for (std::size_t j = 0; j < b.size(); j++)
                    res[i + j] = (int)((res[i + j] + 1LL * a[i] * b[j]) % MOD);
            return res;
        }
        int n = 1;
        while (n < need) n <<= 1;
        a.resize(n, 0);
        b.resize(n, 0);
        dft(a, false);
        dft(b, false);
        for (int i = 0; i < n; i++) a[i] = (int)(1LL * a[i] * b[i] % MOD);
        dft(a, true);
        a.resize(need);
        return a;
    }
}

// 例题：洛谷 P3803 【模板】多项式乘法（NTT）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<int> a(n + 1), b(m + 1);
    for (int i = 0; i <= n; i++) std::cin >> a[i], a[i] %= MOD;
    for (int i = 0; i <= m; i++) std::cin >> b[i], b[i] %= MOD;
    auto c = NTT::multiply(a, b);
    for (std::size_t i = 0; i < c.size(); i++) std::cout << c[i] << " \n"[i + 1 == c.size()];
    return 0;
}
