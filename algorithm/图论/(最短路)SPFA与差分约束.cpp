/*
 * SPFA（负权最短路、负环判定、差分约束）
 * 复杂度：随机图 O(km)，最坏 O(nm)（正权图严禁使用 SPFA，改用 Dijkstra！）
 *
 * 差分约束系统建图口诀：
 *   1. 求最大值（所有变量 <= 某上界）：把所有条件化成 x_v - x_u <= w，连有向边 u -> v (权 w)，跑最短路！
 *      若存在负环则无解。
 *   2. 求最小值（所有变量 >= 某下界）：把所有条件化成 x_v - x_u >= w，连有向边 u -> v (权 w)，跑最长路！
 *      若存在正环则无解。
 *   3. 建立超级源点 0 向所有点 1..n 连权为 0 的边（或初始将 1..n 全部入队、dist 置 0）即可一次性判全图负环！
 */
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using ll = long long;
const ll INF = (1LL << 60);

struct SPFA {
    int n;
    std::vector<std::vector<std::pair<int, ll>>> g;
    std::vector<ll> dist;

    explicit SPFA(int n) : n(n), g(n + 1) {}

    void add_edge(int u, int v, ll w) {
        g[u].push_back({v, w});
    }

    // 1. 单源最短路 + 判从 s 可达的负环；返回 false 表示存在负环
    bool shortest_path(int s) {
        dist.assign(n + 1, INF);
        std::vector<int> cnt(n + 1, 0);
        std::vector<char> inq(n + 1, 0);
        std::queue<int> q;

        dist[s] = 0;
        q.push(s);
        inq[s] = 1;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            inq[u] = 0;
            for (auto [v, w] : g[u]) {
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    cnt[v] = cnt[u] + 1;
                    if (cnt[v] >= n) return false;  // 经过 >= n 条边，必有负环
                    if (!inq[v]) {
                        q.push(v);
                        inq[v] = 1;
                    }
                }
            }
        }
        return true;
    }

    // 2. 判定全图任意位置是否存在负环（等价于超级源点向所有点连 0 边，直接用于差分约束）
    // 返回 true 表示无负环（此时 dist[1..n] 即为一组满足差分约束的可行解），false 表示有负环
    bool has_no_negative_cycle() {
        dist.assign(n + 1, 0);
        std::vector<int> cnt(n + 1, 0);
        std::vector<char> inq(n + 1, 1);
        std::queue<int> q;
        for (int i = 1; i <= n; i++) q.push(i);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            inq[u] = 0;
            for (auto [v, w] : g[u]) {
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    cnt[v] = cnt[u] + 1;
                    if (cnt[v] >= n) return false;
                    if (!inq[v]) {
                        q.push(v);
                        inq[v] = 1;
                    }
                }
            }
        }
        return true;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    SPFA spfa(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        std::cin >> u >> v >> w;
        spfa.add_edge(u, v, w);
    }
    if (!spfa.shortest_path(1) || spfa.dist[n] >= INF / 2) {
        std::cout << "impossible\n";
    } else {
        std::cout << spfa.dist[n] << '\n';
    }
    return 0;
}
