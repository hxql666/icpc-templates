/*
 * 莫比乌斯反演与数论分块（整除分块）
 * 复杂度：线性筛 O(V)，单次二维数论分块查询 O(sqrt(min(n, m)))
 *
 * 核心公式速查：
 *   1. 莫比乌斯反演：
 *      - 约数形式：g(n) = sum_{d|n} f(d)   <=>  f(n) = sum_{d|n} mu(d) * g(n / d)
 *      - 倍数形式：g(n) = sum_{n|d} f(d)   <=>  f(n) = sum_{n|d} mu(d / n) * g(d)
 *   2. 常用恒等式：
 *      - [n == 1] = sum_{d|n} mu(d)
 *      - phi(n) = sum_{d|n} mu(d) * (n / d)
 *      - sum_{d|n} phi(d) = n
 *   3. 经典推论：
 *      - sum_{i=1}^n sum_{j=1}^m [gcd(i, j) == k]
 *        = sum_{d=1}^{min(n/k, m/k)} mu(d) * floor(n / (k*d)) * floor(m / (k*d))
 *      - sum_{i=1}^n sum_{j=1}^m gcd(i, j)
 *        = sum_{d=1}^{min(n, m)} phi(d) * floor(n / d) * floor(m / d)
 */
#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

struct MobiusHelper {
    int max_n;
    std::vector<int> primes, pre_mu;
    std::vector<ll> pre_phi;

    explicit MobiusHelper(int n) : max_n(n), pre_mu(n + 1, 0), pre_phi(n + 1, 0) {
        std::vector<int> mu(n + 1, 0), phi(n + 1, 0);
        std::vector<char> vis(n + 1, 0);
        mu[1] = 1;
        phi[1] = 1;
        for (int i = 2; i <= n; i++) {
            if (!vis[i]) {
                primes.push_back(i);
                mu[i] = -1;
                phi[i] = i - 1;
            }
            for (int p : primes) {
                if (1LL * i * p > n) break;
                vis[i * p] = 1;
                if (i % p == 0) {
                    mu[i * p] = 0;
                    phi[i * p] = phi[i] * p;
                    break;
                } else {
                    mu[i * p] = -mu[i];
                    phi[i * p] = phi[i] * (p - 1);
                }
            }
        }
        for (int i = 1; i <= n; i++) {
            pre_mu[i] = pre_mu[i - 1] + mu[i];
            pre_phi[i] = pre_phi[i - 1] + phi[i];
        }
    }

    // 二维数论分块：求 sum_{i=1}^n sum_{j=1}^m [gcd(i, j) == k]，O(sqrt(min(n, m)))
    ll count_gcd_eq(int n, int m, int k = 1) const {
        n /= k;
        m /= k;
        int lim = std::min(n, m);
        ll res = 0;
        for (int l = 1, r; l <= lim; l = r + 1) {
            r = std::min(n / (n / l), m / (m / l));
            res += 1LL * (pre_mu[r] - pre_mu[l - 1]) * (n / l) * (m / l);
        }
        return res;
    }

    // 二维数论分块：求 sum_{i=1}^n sum_{j=1}^m gcd(i, j)，O(sqrt(min(n, m)))
    ll sum_gcd(int n, int m) const {
        int lim = std::min(n, m);
        ll res = 0;
        for (int l = 1, r; l <= lim; l = r + 1) {
            r = std::min(n / (n / l), m / (m / l));
            res += (pre_phi[r] - pre_phi[l - 1]) * (n / l) * (m / l);
        }
        return res;
    }
};

// 一维数论分块示例：求 sum_{i=1}^n floor(n / i)，O(sqrt(n))
ll sum_floor_div(ll n) {
    ll res = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        res += (n / l) * (r - l + 1);
    }
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    if (!(std::cin >> T)) return 0;
    MobiusHelper mob(100000);
    while (T--) {
        int n, m, k;
        std::cin >> n >> m >> k;
        std::cout << mob.count_gcd_eq(n, m, k) << '\n';
    }
    return 0;
}
