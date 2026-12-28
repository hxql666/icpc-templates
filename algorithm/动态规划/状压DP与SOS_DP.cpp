/*
 * 状压 DP（子集枚举、TSP 哈密顿路径）与 SOS DP（高维前缀和 / 后缀和）
 * 复杂度：
 *   - 枚举所有掩码的子集：sum_{s} 2^popcount(s) = O(3^n)
 *   - TSP 最短哈密顿路径：O(n^2 * 2^n)
 *   - SOS DP：O(n * 2^n)
 */
#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

/* ===== 1. 子集枚举骨架 O(3^n) =====
 * for (int mask = 0; mask < (1 << n); mask++) {
 *     for (int sub = mask; sub; sub = (sub - 1) & mask) {
 *         // sub 是 mask 的所有非空子集
 *     }
 * }
 */

/* ===== 2. 经典状压 DP：最短哈密顿路径（0 -> n-1 经过所有点恰好一次） ===== */
ll shortest_hamilton(int n, const std::vector<std::vector<ll>>& w) {
    int full = 1 << n;
    std::vector<std::vector<ll>> dp(full, std::vector<ll>(n, INF));
    dp[1][0] = 0;
    for (int mask = 1; mask < full; mask++) {
        if (!(mask & 1)) continue;
        for (int u = 0; u < n; u++) {
            if (dp[mask][u] >= INF) continue;
            int rem = ((full - 1) ^ mask);
            while (rem) {
                int v = __builtin_ctz(rem);  // 取最低位 1，避免遍历无效点
                rem &= rem - 1;
                dp[mask | (1 << v)][v] = std::min(dp[mask | (1 << v)][v], dp[mask][u] + w[u][v]);
            }
        }
    }
    return dp[full - 1][n - 1];
}

/* ===== 3. SOS DP（Sum over Subsets / Supersets）O(n * 2^n) ===== */
// 子集和：返回 f[mask] = sum_{sub ⊆ mask} a[sub]
std::vector<ll> sos_subset_sum(int n, std::vector<ll> f) {
    int full = 1 << n;
    for (int bit = 0; bit < n; bit++) {
        for (int mask = 0; mask < full; mask++) {
            if (mask & (1 << bit)) {
                f[mask] += f[mask ^ (1 << bit)];
            }
        }
    }
    return f;
}

// 子集和逆变换（莫比乌斯反演）：从子集和还原原数组
std::vector<ll> sos_subset_inv(int n, std::vector<ll> f) {
    int full = 1 << n;
    for (int bit = 0; bit < n; bit++) {
        for (int mask = 0; mask < full; mask++) {
            if (mask & (1 << bit)) {
                f[mask] -= f[mask ^ (1 << bit)];
            }
        }
    }
    return f;
}

// 超集和：返回 f[mask] = sum_{mask ⊆ sup} a[sup]
std::vector<ll> sos_superset_sum(int n, std::vector<ll> f) {
    int full = 1 << n;
    for (int bit = 0; bit < n; bit++) {
        for (int mask = 0; mask < full; mask++) {
            if (!(mask & (1 << bit))) {
                f[mask] += f[mask | (1 << bit)];
            }
        }
    }
    return f;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::vector<ll>> w(n, std::vector<ll>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) std::cin >> w[i][j];
    std::cout << shortest_hamilton(n, w) << '\n';
    return 0;
}
