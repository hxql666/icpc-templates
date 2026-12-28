/*
 * 基础数论工具：GCD / 安全 LCM / 快速幂 / O(1) 防溢出乘模（__int128 与光速乘）
 * 复杂度：GCD 与快速幂 O(log V)，__int128 / 光速乘 O(1)（比龟速乘快 20 倍！）
 * 扩展欧拉定理（欧拉降幂，处理指数极大如 10^(10^5)）：
 *   a^b ≡ a^(b mod phi(m) + phi(m)) (mod m)   [当 b >= phi(m) 时恒成立，不要求 gcd(a, m) == 1]
 */
#include <climits>
#include <iostream>
#include <numeric>
#include <utility>

using ll = long long;
using ull = unsigned long long;
using i128 = __int128_t;

// 1. GCD 与带溢出检测的安全 LCM
ll my_gcd(ll a, ll b) { return b == 0 ? a : my_gcd(b, a % b); }

// 若 lcm(a, b) > limit 则返回 {0, true}，否则返回 {lcm, false}
std::pair<ll, bool> lcm_safe(ll a, ll b, ll limit = LLONG_MAX) {
    if (a == 0 || b == 0) return {0, false};
    ll g = std::gcd(a, b);
    a /= g;
    if (a > limit / b) return {0, true};
    return {a * b, false};
}

// 2. O(1) 大整数模乘：支持 mod 高达 10^18，绝不溢出
inline ll mul_mod(ll a, ll b, ll mod) {
    return (ll)((i128)(a % mod) * (b % mod) % mod);
}

// 备选：无 __int128 环境下的 O(1) 光速乘（适用于 mod <= 10^18）
inline ull mul_mod_ld(ull a, ull b, ull mod) {
    ll res = (ll)(a * b - (ull)((long double)a / mod * b) * mod);
    if (res < 0) res += (ll)mod;
    if ((ull)res >= mod) res -= (ll)mod;
    return (ull)res;
}

// 3. 快速幂：mod <= 2e9 用常规版；mod > 2e9 用 big_pow_mod
ll qpow(ll a, ll b, ll mod) {
    ll res = 1 % mod;
    a = (a % mod + mod) % mod;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

ll qpow_big(ll a, ll b, ll mod) {
    ll res = 1 % mod;
    a = (a % mod + mod) % mod;
    while (b > 0) {
        if (b & 1) res = mul_mod(res, a, mod);
        a = mul_mod(a, a, mod);
        b >>= 1;
    }
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    ll a, b, p;
    if (!(std::cin >> a >> b >> p)) return 0;
    std::cout << qpow_big(a, b, p) << '\n';
    return 0;
}
