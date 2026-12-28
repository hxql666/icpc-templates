/*
 * BSGS 与扩展 exBSGS（求离散对数）
 * 问题：求最小非负整数 x 满足 a^x ≡ b (mod p)，无解返回 -1
 * 复杂度：O(sqrt(p))（配合防 Hack 哈希表）
 * 说明：
 *   - bsgs：要求 gcd(a, p) == 1
 *   - exbsgs：不要求 a 与 p 互质（自动消去公因子并特判小指数），通杀所有离散对数题！
 */
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <unordered_map>

using ll = long long;
using ull = unsigned long long;

struct CustomHash {
    static ull splitmix64(ull x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    std::size_t operator()(ull x) const {
        static const ull SALT = std::chrono::steady_clock::now().time_since_epoch().count();
        return (std::size_t)splitmix64(x + SALT);
    }
};

// 求解 k * a^x ≡ b (mod p)，保证 gcd(a, p) == 1，返回最小非负解 x（无解返回 -1）
ll bsgs_with_coeff(ll a, ll b, ll p, ll k = 1) {
    a %= p; b %= p; k %= p;
    if (k == b) return 0;
    ll m = (ll)std::ceil(std::sqrt((double)p));
    std::unordered_map<ll, ll, CustomHash> table;
    table.reserve((std::size_t)m * 2);

    // Baby step: 存 b * a^j (0 <= j < m)，覆盖保留最大的 j 使 i*m - j 最小
    ll cur = b;
    for (ll j = 0; j < m; j++) {
        table[cur] = j;
        cur = cur * a % p;
    }

    // 计算 step = a^m % p
    ll step = 1, base = a, e = m;
    while (e > 0) {
        if (e & 1) step = step * base % p;
        base = base * base % p;
        e >>= 1;
    }

    // Giant step: 查找 k * (a^m)^i == b * a^j => k * a^(i*m - j) ≡ b
    cur = k;
    for (ll i = 1; i <= m; i++) {
        cur = cur * step % p;
        auto it = table.find(cur);
        if (it != table.end()) return i * m - it->second;
    }
    return -1;
}

// 扩展 BSGS（任意 a, b, p >= 1，约定 0^0 = 1）
ll exbsgs(ll a, ll b, ll p) {
    a %= p; b %= p;
    if (b == 1 || p == 1) return 0;
    ll k = 1, cnt = 0, g;
    while ((g = std::gcd(a, p)) > 1) {
        if (b % g != 0) return -1;
        b /= g;
        p /= g;
        k = k * (a / g) % p;
        cnt++;
        if (k == b) return cnt;
    }
    ll ans = bsgs_with_coeff(a, b, p, k);
    return ans == -1 ? -1 : ans + cnt;
}

// 例题：洛谷 P4195 【模板】扩展 BSGS
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    ll a, p, b;
    while (std::cin >> a >> p >> b && (a || p || b)) {
        ll ans = exbsgs(a, b, p);
        if (ans == -1) std::cout << "No Solution\n";
        else std::cout << ans << '\n';
    }
    return 0;
}
