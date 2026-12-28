/*
 * AC 自动机（Aho-Corasick Automaton，含 Fail 树逆 BFS 序聚合优化）
 * 复杂度：建树与构建 Fail 指针 O(26 * sum|P|)，文本串匹配 O(|T|)，统计所有模式串出现次数 O(sum|P|)
 * 优化：
 *   1. 动态扩容按需分配，天然支持多测 clear()
 *   2. 直接记录 BFS 访问顺序 order，逆序沿 fail 累加出现次数即可（无需维护入度与二次拓扑队列，代码更短更快！）
 * 例题：洛谷 P5357 【模板】AC 自动机（二次加强版）
 */
#include <algorithm>
#include <array>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using ll = long long;

struct ACAutomaton {
    std::vector<std::array<int, 26>> ch;
    std::vector<int> fail, order;
    std::vector<ll> cnt;  // 每个状态在文本串中出现的次数

    ACAutomaton() { clear(); }

    void clear() {
        ch.assign(1, std::array<int, 26>{});
        fail.assign(1, 0);
        cnt.assign(1, 0);
        order.clear();
    }

    // 插入模式串，返回该模式串对应的终止状态编号（可直接用 end_state[i] 查询第 i 个串的出现次数）
    int insert(const std::string& s) {
        int u = 0;
        for (char c : s) {
            int id = c - 'a';
            if (!ch[u][id]) {
                ch[u][id] = (int)ch.size();
                ch.push_back(std::array<int, 26>{});
                fail.push_back(0);
                cnt.push_back(0);
            }
            u = ch[u][id];
        }
        return u;
    }

    // 构建 Trie 图（补全失配转移）并记录 BFS 序（即为 Fail 树的拓扑序！）
    void build() {
        order.clear();
        order.reserve(ch.size());
        std::queue<int> q;
        for (int c = 0; c < 26; c++) {
            if (ch[0][c]) q.push(ch[0][c]);
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int c = 0; c < 26; c++) {
                int v = ch[u][c];
                if (v) {
                    fail[v] = ch[fail[u]][c];
                    q.push(v);
                } else {
                    ch[u][c] = ch[fail[u]][c];  // 路径压缩构建确定性 Trie 图
                }
            }
        }
    }

    // 在文本串上跑匹配并沿 Fail 树自底向上统计各状态总出现次数
    void match(const std::string& text) {
        std::fill(cnt.begin(), cnt.end(), 0);
        int u = 0;
        for (char c : text) {
            u = ch[u][c - 'a'];
            cnt[u]++;
        }
        // 逆 BFS 序即为 Fail 树自底向上序，直接累加即可！
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int x = order[i];
            cnt[fail[x]] += cnt[x];
        }
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    ACAutomaton ac;
    std::vector<int> end_state(n);
    for (int i = 0; i < n; i++) {
        std::string p;
        std::cin >> p;
        end_state[i] = ac.insert(p);
    }
    ac.build();
    std::string text;
    std::cin >> text;
    ac.match(text);
    for (int i = 0; i < n; i++) std::cout << ac.cnt[end_state[i]] << '\n';
    return 0;
}
