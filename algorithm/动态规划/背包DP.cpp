/*
 * 背包 DP 全家桶：01 背包、完全背包、多重背包（二进制拆分 & 单调队列优化）、分组背包
 * 复杂度：
 *   - 01 / 完全 / 分组背包：O(n * V)
 *   - 多重背包二进制拆分：O(V * sum(log c_i))
 *   - 多重背包单调队列优化：O(n * V)
 */
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;

// 1. 01 背包：每种物品最多选 1 次（容量倒序）
ll knapsack_01(int V, const std::vector<int>& v, const std::vector<ll>& w) {
    std::vector<ll> f(V + 1, 0);
    for (std::size_t i = 0; i < v.size(); i++) {
        for (int j = V; j >= v[i]; j--) {
            f[j] = std::max(f[j], f[j - v[i]] + w[i]);
        }
    }
    return f[V];
}

// 2. 完全背包：每种物品可无限选（容量正序）
ll knapsack_complete(int V, const std::vector<int>& v, const std::vector<ll>& w) {
    std::vector<ll> f(V + 1, 0);
    for (std::size_t i = 0; i < v.size(); i++) {
        for (int j = v[i]; j <= V; j++) {
            f[j] = std::max(f[j], f[j - v[i]] + w[i]);
        }
    }
    return f[V];
}

// 3. 多重背包（二进制拆分）：第 i 种物品最多选 c[i] 次
ll knapsack_multi_binary(int V, const std::vector<int>& v, const std::vector<ll>& w, const std::vector<int>& c) {
    std::vector<ll> f(V + 1, 0);
    for (std::size_t i = 0; i < v.size(); i++) {
        int cnt = c[i];
        for (int k = 1; cnt > 0; k <<= 1) {
            int take = std::min(k, cnt);
            cnt -= take;
            int tv = take * v[i];
            ll tw = take * w[i];
            for (int j = V; j >= tv; j--) {
                f[j] = std::max(f[j], f[j - tv] + tw);
            }
        }
    }
    return f[V];
}

// 4. 多重背包（单调队列优化 O(n * V)）：大数量级首选
ll knapsack_multi_queue(int V, const std::vector<int>& v, const std::vector<ll>& w, const std::vector<int>& c) {
    std::vector<ll> f(V + 1, 0), g(V + 1, 0);
    std::vector<int> q(V + 1);
    for (std::size_t i = 0; i < v.size(); i++) {
        int vi = v[i], ci = c[i];
        ll wi = w[i];
        if ((ll)vi * ci >= V) {  // 退化为完全背包，直接正序
            for (int j = vi; j <= V; j++) f[j] = std::max(f[j], f[j - vi] + wi);
            continue;
        }
        g = f;
        for (int r = 0; r < vi; r++) {
            int hh = 0, tt = -1;
            for (int j = r; j <= V; j += vi) {
                while (hh <= tt && j - q[hh] > ci * vi) hh++;
                // 比较 g[q] - (q - r) / vi * wi
                while (hh <= tt && g[q[tt]] - (ll)(q[tt] - r) / vi * wi <= g[j] - (ll)(j - r) / vi * wi) tt--;
                q[++tt] = j;
                f[j] = g[q[hh]] + (ll)(j - q[hh]) / vi * wi;
            }
        }
    }
    return f[V];
}

// 5. 分组背包：每组内最多选 1 件物品
ll knapsack_group(int V, const std::vector<std::vector<std::pair<int, ll>>>& groups) {
    std::vector<ll> f(V + 1, 0);
    for (const auto& grp : groups) {
        for (int j = V; j >= 0; j--) {
            for (auto [vi, wi] : grp) {
                if (j >= vi) f[j] = std::max(f[j], f[j - vi] + wi);
            }
        }
    }
    return f[V];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, V;
    if (!(std::cin >> n >> V)) return 0;
    std::vector<int> v(n);
    std::vector<ll> w(n);
    for (int i = 0; i < n; i++) std::cin >> v[i] >> w[i];
    std::cout << knapsack_01(V, v, w) << '\n';
    return 0;
}
