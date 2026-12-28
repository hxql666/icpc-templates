/*
 * Miller-Rabin 素性测试 + Pollard-Rho 大整数质因数分解
 * 复杂度：
 *   - Miller-Rabin：O(k * log n)（12 个小素数底数对全部 64 位无符号整数 100% 确定性正确！）
 *   - Pollard-Rho（Brent + 批量 gcd 优化）：期望 O(n^(1/4))，分解 10^18 级别整数仅需数毫秒
 */
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using ll = long long;
using ull = unsigned long long;
using u128 = __uint128_t;

inline ull mul_mod(ull a, ull b, ull mod) {
    return (ull)((u128)a * b % mod);
}

ull pow_mod(ull a, ull b, ull mod) {
    ull res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = mul_mod(res, a, mod);
        a = mul_mod(a, a, mod);
        b >>= 1;
    }
    return res;
}

// 确定性 Miller-Rabin 素性测试（对全部 uint64_t 精确无误）
bool is_prime(ull n) {
    if (n < 2) return false;
    static constexpr ull BASES[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (ull p : BASES) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) d >>= 1, s++;

    for (ull a : BASES) {
        if (a % n == 0) continue;
        ull x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

// Pollard-Rho 找合数 n 的一个非平凡因子（Brent 判环 + 每 127 步批量 gcd）
ull pollard_rho(ull n) {
    if ((n & 1) == 0) return 2;
    static std::mt19937_64 rng((std::uint64_t)std::chrono::steady_clock::now().time_since_epoch().count());
    while (true) {
        ull c = rng() % (n - 1) + 1;
        auto f = [&](ull x) { return (mul_mod(x, x, n) + c) % n; };
        ull x = 0, y = 0, prod = 1, q = 1;
        int step = 0, goal = 1;
        while (true) {
            for (step = 1; step <= goal; step++) {
                y = f(y);
                ull diff = x > y ? x - y : y - x;
                q = mul_mod(prod, diff, n);
                if (q == 0) break;  // 乘积为 0 时立刻回退检测，防止失真
                prod = q;
                if ((step & 127) == 0) {
                    ull g = std::gcd(prod, n);
                    if (g > 1) return g;
                }
            }
            ull g = std::gcd(prod, n);
            if (g > 1) return g;
            if (q == 0) break;      // 当前 c 失败，换随机 c 重试
            x = y;
            goal <<= 1;
        }
    }
}

void factorize_dfs(ull n, std::vector<ull>& fac) {
    if (n == 1) return;
    if (is_prime(n)) {
        fac.push_back(n);
        return;
    }
    ull d = pollard_rho(n);
    while (d == n) d = pollard_rho(n);
    factorize_dfs(d, fac);
    factorize_dfs(n / d, fac);
}

// 返回 n 的所有质因子（按升序排列，含重数）
std::vector<ull> factorize(ull n) {
    std::vector<ull> fac;
    factorize_dfs(n, fac);
    std::sort(fac.begin(), fac.end());
    return fac;
}

// 例题：洛谷 P4718 【模板】Pollard-Rho（求最大质因子）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    if (!(std::cin >> T)) return 0;
    while (T--) {
        ull n;
        std::cin >> n;
        if (is_prime(n)) {
            std::cout << "Prime\n";
        } else {
            auto fac = factorize(n);
            std::cout << fac.back() << '\n';
        }
    }
    return 0;
}
