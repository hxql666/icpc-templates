/*
 * 线性筛（欧拉筛）全能版：素数表 + 最小质因子 minp（O(log x) 分解质因数）+ 欧拉函数 phi + 莫比乌斯函数 mu
 * 复杂度：预处理 O(n)，单次质因数分解 O(log x)
 * 关键修复：严格使用 int / int8_t 存储数组（绝不使用 #define int long long 导致 1e7 规模占用 240MB MLE！）
 */
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

struct LinearSieve {
    int n;
    std::vector<int> primes;
    std::vector<int> minp;   // minp[x]: x 的最小质因子（minp[x] == x 说明 x 是素数）
    std::vector<int> phi;    // 欧拉函数
    std::vector<std::int8_t> mu;  // 莫比乌斯函数 (-1, 0, 1)，仅占 1 字节/元素

    explicit LinearSieve(int n) : n(n), minp(n + 1, 0), phi(n + 1, 0), mu(n + 1, 0) {
        phi[1] = 1;
        mu[1] = 1;
        for (int i = 2; i <= n; i++) {
            if (minp[i] == 0) {
                minp[i] = i;
                primes.push_back(i);
                phi[i] = i - 1;
                mu[i] = -1;
            }
            for (int p : primes) {
                if (1LL * i * p > n) break;
                int v = i * p;
                minp[v] = p;
                if (i % p == 0) {
                    phi[v] = phi[i] * p;
                    mu[v] = 0;
                    break;
                } else {
                    phi[v] = phi[i] * (p - 1);
                    mu[v] = (std::int8_t)(-mu[i]);
                }
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && minp[x] == x; }

    // O(log x) 快速分解质因数（要求 1 <= x <= n），返回 {(质因子, 指数)}
    std::vector<std::pair<int, int>> factorize(int x) const {
        std::vector<std::pair<int, int>> res;
        while (x > 1) {
            int p = minp[x], cnt = 0;
            while (x % p == 0) x /= p, cnt++;
            res.push_back({p, cnt});
        }
        return res;
    }

    // 枚举 x 的所有正约数（通过质因数分解 DFS，O(d(x))）
    std::vector<int> divisors(int x) const {
        auto fac = factorize(x);
        std::vector<int> divs = {1};
        for (auto [p, c] : fac) {
            int sz = (int)divs.size();
            int pw = 1;
            for (int k = 1; k <= c; k++) {
                pw *= p;
                for (int i = 0; i < sz; i++) divs.push_back(divs[i] * pw);
            }
        }
        return divs;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    LinearSieve sieve(n);
    while (q--) {
        int k;
        std::cin >> k;
        std::cout << sieve.primes[k - 1] << '\n';
    }
    return 0;
}
