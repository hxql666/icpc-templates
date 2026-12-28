/*
 * 后缀自动机（Suffix Automaton, SAM）
 * 复杂度：构建 O(|S| * 26)，空间 O(2 * |S| * 26)
 * 关键修复与优化：
 *   1. 动态结构体封装，彻底修复旧版多测时 cnt[clone] 与计数排序数组 c[] 未清空的隐蔽 Bug
 *   2. 显式使用 int 存转移表，绝不用 #define int long long 导致内存翻倍
 * 常用性质：
 *   - 状态 u 代表的子串长度范围为 [len[link[u]] + 1, len[u]]
 *   - 本质不同子串总数 = sum_{u >= 1} (len[u] - len[link[u]])
 *   - calc_endpos() 后，cnt[u] 即为状态 u 所代表子串在原串中的出现次数
 */
#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

using ll = long long;

struct SAM {
    struct State {
        int len = 0;
        int link = -1;
        std::array<int, 26> next{};
    };

    std::vector<State> st;
    std::vector<int> cnt;  // 每个状态的 endpos 集合大小（出现次数）
    int last = 0;

    explicit SAM(int max_len = 0) {
        st.reserve(max_len * 2 + 2);
        cnt.reserve(max_len * 2 + 2);
        clear();
    }

    void clear() {
        st.assign(1, State{});
        cnt.assign(1, 0);
        last = 0;
    }

    void extend(char ch) {
        int c = ch - 'a';
        int cur = (int)st.size();
        st.push_back(State{});
        cnt.push_back(1);  // 新建实态初始出现次数为 1
        st[cur].len = st[last].len + 1;

        int p = last;
        while (p != -1 && !st[p].next[c]) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)st.size();
                st.push_back(st[q]);
                cnt.push_back(0);  // 关键：克隆节点不是新的前缀终止位置，初始 cnt 必须为 0！
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    // 沿后缀链接树自底向上统计各状态的出现次数（O(|S|) 计数排序）
    void calc_endpos() {
        int sz = (int)st.size();
        int max_l = 0;
        for (const auto& s : st) max_l = std::max(max_l, s.len);
        std::vector<int> c(max_l + 1, 0), ord(sz);
        for (int i = 0; i < sz; i++) c[st[i].len]++;
        for (int i = 1; i <= max_l; i++) c[i] += c[i - 1];
        for (int i = sz - 1; i >= 0; i--) ord[--c[st[i].len]] = i;
        for (int i = sz - 1; i >= 1; i--) {
            int u = ord[i];
            if (st[u].link != -1) cnt[st[u].link] += cnt[u];
        }
    }

    ll count_distinct_substrings() const {
        ll ans = 0;
        for (std::size_t i = 1; i < st.size(); i++) {
            ans += st[i].len - st[st[i].link].len;
        }
        return ans;
    }
};

// 例题：洛谷 P3804 【模板】后缀自动机（出现次数 > 1 的子串中，长度 * 出现次数的最大值）
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    if (!(std::cin >> s)) return 0;
    SAM sam((int)s.size());
    for (char ch : s) sam.extend(ch);
    sam.calc_endpos();

    ll ans = 0;
    for (std::size_t i = 1; i < sam.st.size(); i++) {
        if (sam.cnt[i] > 1) ans = std::max(ans, 1LL * sam.st[i].len * sam.cnt[i]);
    }
    std::cout << ans << '\n';
    return 0;
}
