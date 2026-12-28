/*
 * 基环树 DP（Pseudotree / 基环森林求各连通块直径之和）
 * 复杂度：时间 O(n)，空间 O(n)
 * 三步套路：
 *   1. 拓扑排序剥去所有树枝（度为 1 的点），剩余度 >= 2 的点即环上节点
 *   2. 对每个环上节点挂着的外向树做树形 DP（顺带更新树内直径）
 *   3. 沿环提取环序（用 lastEdge ^ 1 跳过反向边，可正确处理 2-环重边），断环倍长 + 单调队列求环上最远点对
 * 例题：IOI 2008 Island（洛谷 P4381）
 */
#include <algorithm>
#include <deque>
#include <iostream>
#include <queue>
#include <vector>

using ll = long long;

struct Pseudotree {
    int n;
    std::vector<int> head, to, nxt, deg;
    std::vector<ll> wt, dp;
    std::vector<char> is_ring, vis;
    int tot = 1;  // 从 1 开始，保证双向边编号为 (2,3), (4,5)...，^1 即反向边

    explicit Pseudotree(int n)
        : n(n), head(n + 1, 0), to(2 * n + 5), nxt(2 * n + 5), deg(n + 1, 0),
          wt(2 * n + 5), dp(n + 1, 0), is_ring(n + 1, 0), vis(n + 1, 0) {}

    void add_edge(int u, int v, ll w) {
        to[++tot] = v; wt[tot] = w; nxt[tot] = head[u]; head[u] = tot;
        to[++tot] = u; wt[tot] = w; nxt[tot] = head[v]; head[v] = tot;
        deg[u]++;
        deg[v]++;
    }

    // 环上点 u 所挂子树内部 DP
    void dfs_tree(int u, int fa, ll& cur_diam) {
        ll mx1 = 0, mx2 = 0;
        for (int i = head[u]; i; i = nxt[i]) {
            int v = to[i];
            if (v == fa || is_ring[v]) continue;
            dfs_tree(v, u, cur_diam);
            ll d = dp[v] + wt[i];
            if (d > mx1) mx2 = mx1, mx1 = d;
            else if (d > mx2) mx2 = d;
        }
        cur_diam = std::max(cur_diam, mx1 + mx2);
        dp[u] = mx1;
    }

    ll solve_component(int s) {
        ll cur_diam = 0;
        std::vector<int> ring;
        std::vector<ll> ew;

        // 1. 提取环序（防 2-环回退）
        int u = s, last_edge = -1;
        while (true) {
            ring.push_back(u);
            int nxt_u = -1, choose = -1;
            ll w = 0;
            for (int i = head[u]; i; i = nxt[i]) {
                int v = to[i];
                if (!is_ring[v] || i == (last_edge ^ 1)) continue;
                nxt_u = v;
                w = wt[i];
                choose = i;
                break;
            }
            ew.push_back(w);
            if (choose == -1 || nxt_u == s) break;
            last_edge = choose;
            u = nxt_u;
        }

        // 2. 挂树 DP
        int sz = (int)ring.size();
        for (int x : ring) {
            vis[x] = 1;
            dfs_tree(x, 0, cur_diam);
        }

        // 3. 断环倍长 + 单调队列：求 max(dp[i] + dp[j] + pre[j] - pre[i])，满足 0 < j - i < sz
        // 注意：IOI Island 题意允许沿环的较长弧走，因此只需限制 j - i < sz（不限制弧长 <= L/2）；
        // 若题目要求必须走环上最短弧，再额外加条件 2 * (pre[j] - pre[q[hh]]) > L。
        std::vector<ll> d2(2 * sz), pre(2 * sz, 0);
        for (int i = 0; i < 2 * sz; i++) d2[i] = dp[ring[i % sz]];
        for (int i = 1; i < 2 * sz; i++) pre[i] = pre[i - 1] + ew[(i - 1) % sz];

        std::deque<int> q;
        for (int j = 0; j < 2 * sz; j++) {
            while (!q.empty() && j - q.front() >= sz) q.pop_front();
            if (!q.empty()) {
                int i = q.front();
                cur_diam = std::max(cur_diam, d2[j] + d2[i] + pre[j] - pre[i]);
            }
            while (!q.empty() && d2[q.back()] - pre[q.back()] <= d2[j] - pre[j]) {
                q.pop_back();
            }
            q.push_back(j);
        }
        return cur_diam;
    }

    ll sum_diameters() {
        std::queue<int> q;
        for (int i = 1; i <= n; i++) {
            if (deg[i] == 1) q.push(i);
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = head[u]; i; i = nxt[i]) {
                int v = to[i];
                if (--deg[v] == 1) q.push(v);
            }
        }
        for (int i = 1; i <= n; i++) {
            if (deg[i] >= 2) is_ring[i] = 1;
        }
        ll total = 0;
        for (int i = 1; i <= n; i++) {
            if (is_ring[i] && !vis[i]) total += solve_component(i);
        }
        return total;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    Pseudotree pt(n);
    for (int i = 1; i <= n; i++) {
        int v;
        ll w;
        std::cin >> v >> w;
        pt.add_edge(i, v, w);
    }
    std::cout << pt.sum_diameters() << '\n';
    return 0;
}
