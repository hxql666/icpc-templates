/*
 * 区间 DP（线形 & 环形石子合并）
 * 复杂度：O(n^3)
 * 要点：
 *   1. 按区间长度 len 从小到大枚举
 *   2. 环形区间 DP 通用技巧：把数组倍长拼成 2n，最后在所有长度为 n 的区间 [i, i+n-1] 取极值
 */
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

// 线形石子合并最小代价（1-indexed）
ll linear_stone_merge(const std::vector<ll>& a) {
    int n = (int)a.size() - 1;
    std::vector<ll> s(n + 1, 0);
    for (int i = 1; i <= n; i++) s[i] = s[i - 1] + a[i];

    std::vector<std::vector<ll>> f(n + 1, std::vector<ll>(n + 1, INF));
    for (int i = 1; i <= n; i++) f[i][i] = 0;

    for (int len = 2; len <= n; len++) {
        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            ll cost = s[r] - s[l - 1];
            for (int k = l; k < r; k++) {
                f[l][r] = std::min(f[l][r], f[l][k] + f[k + 1][r] + cost);
            }
        }
    }
    return f[1][n];
}

// 环形石子合并（返回 {最小代价, 最大代价}）
std::pair<ll, ll> circular_stone_merge(const std::vector<ll>& a) {
    int n = (int)a.size() - 1;
    int m = 2 * n;
    std::vector<ll> s(m + 1, 0);
    for (int i = 1; i <= m; i++) s[i] = s[i - 1] + a[(i - 1) % n + 1];

    std::vector<std::vector<ll>> fmin(m + 1, std::vector<ll>(m + 1, INF));
    std::vector<std::vector<ll>> fmax(m + 1, std::vector<ll>(m + 1, -INF));
    for (int i = 1; i <= m; i++) fmin[i][i] = fmax[i][i] = 0;

    for (int len = 2; len <= n; len++) {
        for (int l = 1; l + len - 1 <= m; l++) {
            int r = l + len - 1;
            ll cost = s[r] - s[l - 1];
            for (int k = l; k < r; k++) {
                fmin[l][r] = std::min(fmin[l][r], fmin[l][k] + fmin[k + 1][r] + cost);
                fmax[l][r] = std::max(fmax[l][r], fmax[l][k] + fmax[k + 1][r] + cost);
            }
        }
    }
    ll ans_min = INF, ans_max = -INF;
    for (int i = 1; i <= n; i++) {
        ans_min = std::min(ans_min, fmin[i][i + n - 1]);
        ans_max = std::max(ans_max, fmax[i][i + n - 1]);
    }
    return {ans_min, ans_max};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) std::cin >> a[i];
    std::cout << linear_stone_merge(a) << '\n';
    return 0;
}
