/*
 * 字典树（字符串 Trie + 01-Trie 最大/最小异或值）
 * 复杂度：
 *   - 字符串 Trie：插入 / 查询 / 删除均 O(|S|)
 *   - 01-Trie：插入 / 删除 / 查询最大或最小异或值均 O(B)（B = 30 或 60）
 * 关键修复与优化：
 *   动态按需分配节点（vector::push_back），彻底解决旧版一初始化就开 104MB 导致多测 TLE/MLE 的问题
 */
#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

using ll = long long;

/* ===== 1. 字符串 Trie（默认小写字母 a-z） ===== */
struct StringTrie {
    std::vector<std::array<int, 26>> ch;
    std::vector<int> pass_cnt, end_cnt;  // 经过该节点的串数、以该节点结尾的串数

    StringTrie() { clear(); }

    void clear() {
        ch.assign(1, std::array<int, 26>{});
        pass_cnt.assign(1, 0);
        end_cnt.assign(1, 0);
    }

    void insert(const std::string& s) {
        int u = 0;
        pass_cnt[u]++;
        for (char c : s) {
            int id = c - 'a';
            if (!ch[u][id]) {
                ch[u][id] = (int)ch.size();
                ch.push_back(std::array<int, 26>{});
                pass_cnt.push_back(0);
                end_cnt.push_back(0);
            }
            u = ch[u][id];
            pass_cnt[u]++;
        }
        end_cnt[u]++;
    }

    int count_word(const std::string& s) const {
        int u = 0;
        for (char c : s) {
            int id = c - 'a';
            if (!ch[u][id]) return 0;
            u = ch[u][id];
        }
        return end_cnt[u];
    }

    int count_prefix(const std::string& s) const {
        int u = 0;
        for (char c : s) {
            int id = c - 'a';
            if (!ch[u][id]) return 0;
            u = ch[u][id];
        }
        return pass_cnt[u];
    }
};

/* ===== 2. 01-Trie（支持插入、删除、求集合中与 x 异或的最大/最小值、统计异或 < K 的个数） ===== */
template <int MAX_BIT = 30>
struct BinaryTrie {
    std::vector<std::array<int, 2>> ch;
    std::vector<int> cnt;

    BinaryTrie() { clear(); }

    void clear() {
        ch.assign(1, {0, 0});
        cnt.assign(1, 0);
    }

    // delta = +1 插入，delta = -1 删除（删除时保证 x 在集合中）
    void modify(ll x, int delta) {
        int u = 0;
        cnt[u] += delta;
        for (int b = MAX_BIT; b >= 0; b--) {
            int bit = (int)((x >> b) & 1);
            if (!ch[u][bit]) {
                ch[u][bit] = (int)ch.size();
                ch.push_back({0, 0});
                cnt.push_back(0);
            }
            u = ch[u][bit];
            cnt[u] += delta;
        }
    }

    void insert(ll x) { modify(x, 1); }
    void erase(ll x) { modify(x, -1); }

    // 查询集合中与 x 异或的最大值（要求集合非空）
    ll max_xor(ll x) const {
        int u = 0;
        ll res = 0;
        for (int b = MAX_BIT; b >= 0; b--) {
            int bit = (int)((x >> b) & 1);
            int want = bit ^ 1;
            if (ch[u][want] && cnt[ch[u][want]] > 0) {
                res |= (1LL << b);
                u = ch[u][want];
            } else {
                u = ch[u][bit];
            }
        }
        return res;
    }

    // 统计集合中有多少个元素 y 满足 (y ^ x) < K
    int count_xor_less(ll x, ll K) const {
        int u = 0, res = 0;
        for (int b = MAX_BIT; b >= 0 && u >= 0; b--) {
            int xb = (int)((x >> b) & 1);
            int kb = (int)((K >> b) & 1);
            if (kb == 1) {
                // 此位异或为 0 的分支（即 bit == xb）必然严格小于 K，全部累加
                if (ch[u][xb]) res += cnt[ch[u][xb]];
                u = ch[u][xb ^ 1];
            } else {
                u = ch[u][xb];
            }
            if (!u) break;
        }
        return res;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    BinaryTrie<30> bt;
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ll x;
        std::cin >> x;
        if (i > 0) ans = std::max(ans, bt.max_xor(x));
        bt.insert(x);
    }
    std::cout << ans << '\n';
    return 0;
}
