/*
 * 组合数学全家桶：阶乘逆元预处理 C(n, k) / A(n, k) + Lucas 定理 + 常用计数公式
 * 复杂度：
 *   - 预处理 O(N)，单次 C(n, k) 查询 O(1)
 *   - Lucas 定理（素数模 p 较小，n, k 可达 10^18）：预处理 O(p)，单次 O(log_p n)
 * 关键修复：C(n, k) / A(n, k) 加入合法边界判定 (k < 0 || k > n 返回 0)，防止负下标越界！
 *
 * 常用计数公式速查：
 *   1. 卡特兰数：Cat(n) = C(2n, n) / (n + 1) = C(2n, n) - C(2n, n - 1)
 *   2. 错排数：D(0)=1, D(1)=0, D(n) = (n - 1) * (D(n - 1) + D(n - 2))
 *   3. 隔板法：x_1 + ... + x_k = n 的非负整数解个数 = C(n + k - 1, k - 1)
 *   4. 第二类斯特林数：S(n, k) = S(n - 1, k - 1) + k * S(n - 1, k)
 *      容斥通项：S(n, k) = (1 / k!) * sum_{i=0}^k (-1)^i * C(k, i) * (k - i)^n
 *   5. 范德蒙德卷积：sum_{i=0}^k C(n, i) * C(m, k - i) = C(n + m, k)
 *   6. 上指标求和（曲棍球棒恒等式）：sum_{i=k}^n C(i, k) = C(n + 1, k + 1)
 */
#include <iostream>
#include <vector>

using ll = long long;

struct Comb {
    ll mod;
    int max_n;
    std::vector<ll> fac, inv_fac;

    static ll qpow(ll a, ll b, ll p) {
        ll res = 1;
        a %= p;
        while (b > 0) {
            if (b & 1) res = res * a % p;
            a = a * a % p;
            b >>= 1;
        }
        return res;
    }

    Comb(int n, ll mod = 998244353LL) : mod(mod), max_n(n), fac(n + 1), inv_fac(n + 1) {
        fac[0] = 1;
        for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % mod;
        inv_fac[n] = qpow(fac[n], mod - 2, mod);
        for (int i = n; i >= 1; i--) inv_fac[i - 1] = inv_fac[i] * i % mod;
    }

    ll C(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fac[n] * inv_fac[k] % mod * inv_fac[n - k] % mod;
    }

    ll A(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fac[n] * inv_fac[n - k] % mod;
    }

    ll invC(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return inv_fac[n] * fac[k] % mod * fac[n - k] % mod;
    }

    ll catalan(int n) const {
        return (C(2 * n, n) - C(2 * n, n - 1) + mod) % mod;
    }

    // Lucas 定理：当 mod 为素数且 max_n >= mod - 1 时，可求 n, k <= 10^18 的 C(n, k) % mod
    ll lucas(ll n, ll k) const {
        if (k < 0 || k > n) return 0;
        ll res = 1;
        while (n > 0 || k > 0) {
            res = res * C((int)(n % mod), (int)(k % mod)) % mod;
            if (res == 0) break;
            n /= mod;
            k /= mod;
        }
        return res;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    if (!(std::cin >> T)) return 0;
    Comb comb(1000000, 998244353LL);
    while (T--) {
        int n, k;
        std::cin >> n >> k;
        std::cout << comb.C(n, k) << '\n';
    }
    return 0;
}
