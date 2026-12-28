/*
 * 中国剩余定理（CRT 与扩展 exCRT）
 * 求解同余方程组：x ≡ a[i] (mod m[i])，返回最小非负整数解（无解返回 -1）
 * 复杂度：O(n log M)
 * 关键修复：所有乘法一律采用 __int128 防溢出（旧版 64 位乘法在 m[i] ~ 10^12 时必然溢出 WA！）
 */
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;
using i128 = __int128_t;

ll exgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1, y = 0; return a; }
    ll g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

// 1. 扩展中国剩余定理 exCRT（不要求 m[i] 两两互质，兼容所有 CRT 场景！）
//    返回 {最小非负解 x, 合并后的总模数 lcm(m)}；无解返回 {-1, -1}
std::pair<ll, ll> excrt(const std::vector<ll>& a, const std::vector<ll>& m) {
    ll x = (a[0] % m[0] + m[0]) % m[0];
    ll M = m[0];
    for (std::size_t i = 1; i < a.size(); i++) {
        ll mi = m[i];
        ll ai = (a[i] % mi + mi) % mi;
        // 解方程：x + k * M ≡ ai (mod mi)  =>  k * M ≡ (ai - x) (mod mi)
        ll k, y;
        ll g = exgcd(M, mi, k, y);
        ll diff = (ai - x) % mi;
        if (diff < 0) diff += mi;
        if (diff % g != 0) return {-1, -1};  // 无解

        ll mod_k = mi / g;
        k = (ll)((i128)(k % mod_k + mod_k) * (diff / g) % mod_k);
        ll new_M = (ll)((i128)M * mod_k);
        x = (ll)(((i128)x + (i128)k * M) % new_M);
        if (x < 0) x += new_M;
        M = new_M;
    }
    return {x, M};
}

// 例题：洛谷 P4777 【模板】扩展中国剩余定理（EXCRT）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<ll> a(n), m(n);
    for (int i = 0; i < n; i++) std::cin >> m[i] >> a[i];
    std::cout << excrt(a, m).first << '\n';
    return 0;
}
