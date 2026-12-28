/*
 * 斜率优化 DP（Convex Hull Trick，单调队列版 + 凸包二分版）
 * 复杂度：
 *   - x 单调递增、k 单调递增：单调队列 O(n)
 *   - x 单调递增、k 不单调：凸包上二分 O(n log n)
 *   - 若 x 与 k 均不单调：直接使用「数据结构/李超线段树.cpp」
 * 要点：
 *   1. 目标：dp[i] = min_{j < i} { y[j] - k(i) * x[j] } + const(i)
 *   2. 叉积比较一律用 __int128，彻底避免 64 位乘法溢出
 */
#include <iostream>
#include <vector>

using ll = long long;
using i128 = __int128_t;

struct LowerConvexHull {
    struct Pt {
        ll x, y;
        int id;
    };
    std::vector<Pt> q;
    int hd = 0;

    // 要求插入点 x 单调不降；返回 (b - a) 与 (c - b) 是否构成非严格下凸（<=0 表示 b 应淘汰）
    // 即 slope(a, b) >= slope(b, c)
    static bool bad(const Pt& a, const Pt& b, const Pt& c) {
        return (i128)(b.y - a.y) * (c.x - b.x) >= (i128)(c.y - b.y) * (b.x - a.x);
    }

    void clear() { q.clear(); hd = 0; }

    // 插入决策点 (x, y)（保证 x 单调不降）
    void push(ll x, ll y, int id = -1) {
        Pt p{x, y, id};
        // 若 x 相同，只保留 y 更小的点
        if ((int)q.size() > hd && q.back().x == x) {
            if (q.back().y <= y) return;
            q.pop_back();
        }
        while ((int)q.size() - hd >= 2 && bad(q[q.size() - 2], q.back(), p)) {
            q.pop_back();
        }
        q.push_back(p);
    }

    // 方式 1：查询斜率 k 单调递增时的最优决策点（均摊 O(1)）
    Pt query_mono(ll k) {
        while ((int)q.size() - hd >= 2) {
            const Pt& a = q[hd];
            const Pt& b = q[hd + 1];
            if ((i128)(b.y - a.y) <= (i128)k * (b.x - a.x)) hd++;
            else break;
        }
        return q[hd];
    }

    // 方式 2：查询斜率 k 任意（不单调）时的最优决策点（O(log n)，注意不可与 query_mono 混用）
    Pt query_binary(ll k) const {
        int l = hd, r = (int)q.size() - 1;
        while (l < r) {
            int mid = l + (r - l) / 2;
            const Pt& a = q[mid];
            const Pt& b = q[mid + 1];
            if ((i128)(b.y - a.y) <= (i128)k * (b.x - a.x)) l = mid + 1;
            else r = mid;
        }
        return q[l];
    }
};

/*
 * 经典例题：玩具装箱（洛谷 P3195）
 * dp[i] = min_{0 <= j < i} (dp[j] + (A[i] - B[j])^2)
 * 其中 A[i] = s[i] + i，B[j] = s[j] + j + L + 1
 * 展开：dp[i] = A[i]^2 + min ( (dp[j] + B[j]^2) - 2*A[i]*B[j] )
 * 令 x = B[j], y = dp[j] + B[j]^2, k = 2*A[i]
 */
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    ll L;
    if (!(std::cin >> n >> L)) return 0;
    std::vector<ll> s(n + 1, 0), A(n + 1, 0), B(n + 1, 0), dp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        std::cin >> s[i];
        s[i] += s[i - 1];
        A[i] = s[i] + i;
        B[i] = s[i] + i + L + 1;
    }
    B[0] = L + 1;

    LowerConvexHull cht;
    cht.push(B[0], B[0] * B[0], 0);
    for (int i = 1; i <= n; i++) {
        auto best = cht.query_mono(2 * A[i]);
        int j = best.id;
        dp[i] = dp[j] + (A[i] - B[j]) * (A[i] - B[j]);
        cht.push(B[i], dp[i] + B[i] * B[i], i);
    }
    std::cout << dp[n] << '\n';
    return 0;
}
