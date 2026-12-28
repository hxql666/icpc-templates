/*
 * 最小费用最大流（MCMF）：
 *   方案 1：Dinic-SPFA 多路增广版（比单路 EK-SPFA 快 3~5 倍，支持负权边）
 *   方案 2：Primal-Dual 原始对偶版（Johnson 势能 + Dijkstra，彻底防卡 SPFA！）
 * 选型建议：
 *   - 常规带负费用或随机稀疏图：直接用 DinicMCMF（写起来短、多路增广常数极小）
 *   - 出题人构造网格图/卡 SPFA 的费用流题：用 PrimalDualMCMF（严格 O(F * m log n)）
 *   - 若题目求「最大费用最大流」：将费用取反 (-cost) 建边即可；
 *     若求「最小费用可行流（不一定最大流）」：当最短路 dis[t] >= 0 时提前 break！
 */
#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

/* ===== 方案 1：多路增广 Dinic-SPFA（通用高速版） ===== */
struct DinicMCMF {
    struct Edge {
        int to, rev;
        ll cap, cost;
    };

    int n;
    std::vector<std::vector<Edge>> g;
    std::vector<ll> dis;
    std::vector<int> cur;
    std::vector<char> vis, inq;

    explicit DinicMCMF(int n)
        : n(n), g(n + 1), dis(n + 1), cur(n + 1), vis(n + 1), inq(n + 1) {}

    void add_edge(int u, int v, ll cap, ll cost) {
        g[u].push_back({v, (int)g[v].size(), cap, cost});
        g[v].push_back({u, (int)g[u].size() - 1, 0, -cost});
    }

    bool spfa(int s, int t) {
        std::fill(dis.begin(), dis.end(), INF);
        std::fill(inq.begin(), inq.end(), 0);
        std::queue<int> q;
        dis[s] = 0;
        q.push(s);
        inq[s] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            inq[u] = 0;
            for (const auto& e : g[u]) {
                if (e.cap > 0 && dis[e.to] > dis[u] + e.cost) {
                    dis[e.to] = dis[u] + e.cost;
                    if (!inq[e.to]) q.push(e.to), inq[e.to] = 1;
                }
            }
        }
        return dis[t] < INF;
    }

    ll dfs(int u, int t, ll lim, ll& total_cost) {
        if (u == t) return lim;
        vis[u] = 1;  // 防止 0 费用环死循环
        ll flow = 0;
        for (int& i = cur[u]; i < (int)g[u].size(); i++) {
            Edge& e = g[u][i];
            if (!vis[e.to] && e.cap > 0 && dis[e.to] == dis[u] + e.cost) {
                ll pushed = dfs(e.to, t, std::min(lim - flow, e.cap), total_cost);
                if (pushed > 0) {
                    e.cap -= pushed;
                    g[e.to][e.rev].cap += pushed;
                    flow += pushed;
                    total_cost += pushed * e.cost;
                    if (flow == lim) break;
                }
            }
        }
        // 仅在成功推流时解除标记；若 flow == 0 保持 vis[u] = 1 相当于炸点优化
        if (flow > 0) vis[u] = 0;
        return flow;
    }

    std::pair<ll, ll> solve(int s, int t) {
        ll max_flow = 0, min_cost = 0;
        while (spfa(s, t)) {
            std::fill(cur.begin(), cur.end(), 0);
            std::fill(vis.begin(), vis.end(), 0);
            max_flow += dfs(s, t, INF, min_cost);
        }
        return {max_flow, min_cost};
    }
};

/* ===== 方案 2：Primal-Dual（Johnson 势能 + Dijkstra，防卡 SPFA） ===== */
struct PrimalDualMCMF {
    struct Edge {
        int to, rev;
        ll cap, cost;
    };

    int n;
    std::vector<std::vector<Edge>> g;
    std::vector<ll> pot, dis;
    std::vector<int> pre_v, pre_e;

    explicit PrimalDualMCMF(int n)
        : n(n), g(n + 1), pot(n + 1, 0), dis(n + 1), pre_v(n + 1), pre_e(n + 1) {}

    void add_edge(int u, int v, ll cap, ll cost) {
        g[u].push_back({v, (int)g[v].size(), cap, cost});
        g[v].push_back({u, (int)g[u].size() - 1, 0, -cost});
    }

    // 若初始存在负费用边（无负环），先跑一次 SPFA 初始化势能 pot
    void init_pot_spfa(int s) {
        std::fill(pot.begin(), pot.end(), INF);
        std::vector<char> inq(n + 1, 0);
        std::queue<int> q;
        pot[s] = 0;
        q.push(s);
        inq[s] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            inq[u] = 0;
            for (const auto& e : g[u]) {
                if (e.cap > 0 && pot[e.to] > pot[u] + e.cost) {
                    pot[e.to] = pot[u] + e.cost;
                    if (!inq[e.to]) q.push(e.to), inq[e.to] = 1;
                }
            }
        }
    }

    std::pair<ll, ll> solve(int s, int t, bool has_neg_cost = false) {
        if (has_neg_cost) init_pot_spfa(s);
        else std::fill(pot.begin(), pot.end(), 0);

        ll max_flow = 0, min_cost = 0;
        using P = std::pair<ll, int>;

        while (true) {
            std::fill(dis.begin(), dis.end(), INF);
            std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
            dis[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d > dis[u]) continue;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    const auto& e = g[u][i];
                    if (e.cap > 0) {
                        ll nd = d + e.cost + pot[u] - pot[e.to];
                        if (nd < dis[e.to]) {
                            dis[e.to] = nd;
                            pre_v[e.to] = u;
                            pre_e[e.to] = i;
                            pq.push({nd, e.to});
                        }
                    }
                }
            }
            if (dis[t] >= INF) break;
            for (int i = 1; i <= n; i++) {
                if (dis[i] < INF) pot[i] += dis[i];
            }
            ll pushed = INF;
            for (int u = t; u != s; u = pre_v[u]) {
                pushed = std::min(pushed, g[pre_v[u]][pre_e[u]].cap);
            }
            for (int u = t; u != s; u = pre_v[u]) {
                Edge& e = g[pre_v[u]][pre_e[u]];
                e.cap -= pushed;
                g[u][e.rev].cap += pushed;
            }
            max_flow += pushed;
            min_cost += pushed * pot[t];
        }
        return {max_flow, min_cost};
    }
};

// 例题：洛谷 P3381 【模板】最小费用最大流
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s, t;
    if (!(std::cin >> n >> m >> s >> t)) return 0;
    DinicMCMF mcmf(n);
    while (m--) {
        int u, v;
        ll w, c;
        std::cin >> u >> v >> w >> c;
        mcmf.add_edge(u, v, w, c);
    }
    auto [flow, cost] = mcmf.solve(s, t);
    std::cout << flow << ' ' << cost << '\n';
    return 0;
}
