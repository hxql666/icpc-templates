/*
 * Dinic 最大流算法（当前弧优化 + 炸点优化 + 多路增广）
 * 复杂度：
 *   - 一般网络：O(V^2 * E)
 *   - 单位容量网络（如二分图最大匹配）：O(E * sqrt(V))，可轻松跑过 1e5 级别匹配！
 * 关键修复与优化：
 *   1. 加入炸点优化（flow == 0 时令 dep[u] = -1），杜绝同层重复进入死胡同
 *   2. 跑完完整分层 BFS 并将 cur 统一重置为 0，消除提前 return 导致部分点 cur 未刷新的隐患
 *   3. 每轮 BFS 后只需一次 dfs(s, t, INF) 即可榨干整个阻塞流
 * 常用衍生：
 *   - 最小割：跑完 Dinic 后，最后一次 BFS 中 dep[u] != -1 的点构成 S 侧，dep[u] == -1 构成 T 侧
 *   - 无源汇 / 有源汇上下界可行流：下界先流满，统计各点净流入 d[u]，连超级源汇补齐
 */
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

struct Dinic {
    struct Edge {
        int to, rev;
        ll cap;
    };

    int n;
    std::vector<std::vector<Edge>> g;
    std::vector<int> dep, cur;

    explicit Dinic(int n) : n(n), g(n + 1), dep(n + 1), cur(n + 1) {}

    void add_edge(int u, int v, ll cap) {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }

    bool bfs(int s, int t) {
        std::fill(dep.begin(), dep.end(), -1);
        std::queue<int> q;
        dep[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto& e : g[u]) {
                if (e.cap > 0 && dep[e.to] == -1) {
                    dep[e.to] = dep[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return dep[t] != -1;
    }

    ll dfs(int u, int t, ll lim) {
        if (u == t || lim == 0) return lim;
        ll flow = 0;
        for (int& i = cur[u]; i < (int)g[u].size(); i++) {
            Edge& e = g[u][i];
            if (dep[e.to] == dep[u] + 1 && e.cap > 0) {
                ll pushed = dfs(e.to, t, std::min(lim - flow, e.cap));
                if (pushed > 0) {
                    e.cap -= pushed;
                    g[e.to][e.rev].cap += pushed;
                    flow += pushed;
                    if (flow == lim) return flow;  // 榨干上限立刻返回，不移动 cur[u]
                }
            }
        }
        if (flow == 0) dep[u] = -1;  // 炸点优化：u 无法再到达汇点
        return flow;
    }

    ll max_flow(int s, int t) {
        ll ans = 0;
        while (bfs(s, t)) {
            std::fill(cur.begin(), cur.end(), 0);
            ans += dfs(s, t, INF);
        }
        return ans;
    }
};

// 例题：洛谷 P3376 【模板】网络最大流
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s, t;
    if (!(std::cin >> n >> m >> s >> t)) return 0;
    Dinic dinic(n);
    while (m--) {
        int u, v;
        ll c;
        std::cin >> u >> v >> c;
        dinic.add_edge(u, v, c);
    }
    std::cout << dinic.max_flow(s, t) << '\n';
    return 0;
}
