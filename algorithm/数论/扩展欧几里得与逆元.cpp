/*
 * 扩展欧几里得（exgcd）与四大求逆元方案
 * 包含：
 *   1. exgcd 解 a*x + b*y = gcd(a, b) 及不定方程 a*x + b*y = c 的最小非负整数解
 *   2. 任意模数逆元（exgcd，要求 gcd(a, mod) == 1）：O(log mod)
 *   3. 素数模数逆元（费马小定理）：O(log mod)
 *   4. 线性求 1..n 的逆元（mod 为素数）：O(n)
 *   5. 离线线性求任意 n 个数的逆元（前缀积技巧，mod 为素数）：O(n + log mod)！
 */
#include <iostream>
#include <vector>

using ll = long long;

// 1. 扩展欧几里得：求 x, y 满足 a*x + b*y = gcd(a, b)，返回非负 gcd
ll exgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1, y = 0; return a; }
    ll g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

// 2. 解线性不定方程 a*x + b*y = c（a > 0, b > 0），若无解返回 false；
//    有解时给出 x 为最小非负整数的特解，通解为 x + k*(b/g), y - k*(a/g)
bool solve_diophantine(ll a, ll b, ll c, ll& x, ll& y) {
    ll g = exgcd(a, b, x, y);
    if (c % g != 0) return false;
    ll dx = b / g;
    x = (ll)((__int128_t)x * (c / g) % dx);
    if (x < 0) x += dx;
    y = (c - a * x) / b;
    return true;
}

// 3. 通用模逆元（不要求 mod 是素数，只需 gcd(a, mod) == 1；无逆元返回 -1）
ll inv_exgcd(ll a, ll mod) {
    ll x, y;
    ll g = exgcd((a % mod + mod) % mod, mod, x, y);
    if (g != 1) return -1;
    return (x % mod + mod) % mod;
}

// 4. 素数模逆元（费马小定理）
ll qpow(ll a, ll b, ll mod) {
    ll res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
ll inv_fermat(ll a, ll mod) { return qpow(a % mod, mod - 2, mod); }

// 5. 线性递推求 1..n 的逆元（mod 为素数，O(n)）
std::vector<ll> linear_invs(int n, ll mod) {
    std::vector<ll> inv(n + 1, 0);
    if (n >= 1) inv[1] = 1;
    for (int i = 2; i <= n; i++) {
        inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    }
    return inv;
}

// 6. 离线 O(n + log mod) 求任意序列 a[0..n-1] 每个元素的逆元（mod 为素数，所有 a[i] != 0）
std::vector<ll> batch_invs(const std::vector<ll>& a, ll mod) {
    int n = (int)a.size();
    std::vector<ll> pre(n + 1, 1), inv(n);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] * (a[i] % mod) % mod;
    ll cur = inv_fermat(pre[n], mod);
    for (int i = n - 1; i >= 0; i--) {
        inv[i] = cur * pre[i] % mod;
        cur = cur * (a[i] % mod) % mod;
    }
    return inv;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    ll a, b;
    if (!(std::cin >> a >> b)) return 0;
    std::cout << inv_exgcd(a, b) << '\n';
    return 0;
}
