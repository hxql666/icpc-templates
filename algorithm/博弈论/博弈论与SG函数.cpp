/*
 * 组合博弈论与 SG 函数（Sprague-Grundy Theorem）
 * 复杂度：有向无环图求全部 SG 值 O(V + E)
 *
 * 常见博弈结论速查（返回 true 表示先手必胜）：
 *   1. 巴什博弈 (Bash)：一堆 n 个，每次取 1..m 个 -> n % (m + 1) != 0 先手胜
 *   2. 尼姆博弈 (Nim)：n 堆，每次从一堆取任意正数 -> XOR(a[i]) != 0 先手胜
 *   3. 反尼姆 (Anti-Nim / SJ 定理)：取走最后一颗者败：
 *      - 所有堆 <= 1 时：异或和 == 0（即堆数为偶数）先手胜
 *      - 存在某堆 > 1 时：异或和 != 0 先手胜
 *   4. 阶梯 Nim (Staircase Nim)：从第 i 阶移若干到第 i-1 阶 -> 等价于只看所有奇数阶的 Nim
 *   5. 威佐夫博弈 (Wythoff)：两堆 (a, b)，可取一堆任意或两堆同取相同数量
 *      -> 设 a <= b，先手必败当且仅当 a == floor((b - a) * (1 + sqrt(5)) / 2)
 *   6. 斐波那契博弈：一堆 n >= 2，首次不能全取，之后每次至多取上次 2 倍
 *      -> n 不是斐波那契数时先手胜
 *   7. 树上删边游戏 (Colon 原理)：以根为基准，叶节点 SG = 0，非叶节点 SG[u] = XOR_{v in son(u)} (SG[v] + 1)
 */
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

using ll = long long;

// 1. 经典 Nim
bool nim_win(const std::vector<ll>& a) {
    ll x = 0;
    for (ll v : a) x ^= v;
    return x != 0;
}

// 2. Anti-Nim (SJ 定理)
bool anti_nim_win(const std::vector<ll>& a) {
    ll x = 0;
    bool has_gt1 = false;
    for (ll v : a) {
        x ^= v;
        if (v > 1) has_gt1 = true;
    }
    return has_gt1 ? (x != 0) : (x == 0);
}

// 3. 威佐夫博弈（long double 精度对 1e15 以内安全；更大可用高精度黄金比例）
bool wythoff_win(ll a, ll b) {
    if (a > b) std::swap(a, b);
    static const long double PHI = (1.0L + std::sqrtl(5.0L)) / 2.0L;
    ll k = b - a;
    return a != (ll)(k * PHI);
}

// 4. 一般有向无环图 SG 函数：严格 O(V + E)，避免在栈上开大数组
struct SGGraph {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> sg;

    explicit SGGraph(int n) : n(n), g(n + 1), sg(n + 1, -1) {}

    void add_edge(int u, int v) { g[u].push_back(v); }

    int get_sg(int u) {
        if (sg[u] != -1) return sg[u];
        int deg = (int)g[u].size();
        // 先递归求出所有后继的 SG，避免局部标记数组长期占栈
        std::vector<int> vals;
        vals.reserve(deg);
        for (int v : g[u]) vals.push_back(get_sg(v));

        // mex 一定不超过出度 deg
        std::vector<char> vis(deg + 1, 0);
        for (int x : vals) {
            if (x <= deg) vis[x] = 1;
        }
        int mex = 0;
        while (vis[mex]) mex++;
        return sg[u] = mex;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<ll> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    std::cout << (nim_win(a) ? "First" : "Second") << '\n';
    return 0;
}
