/*
 * 后缀数组（Suffix Array + Height/LCP + ST 表 O(1) 任意两后缀 LCP）
 * 复杂度：构建 SA 与 height 为 O(n log n)，构建 ST 表 O(n log n)，单次 LCP 查询 O(1)
 * 定义（0-indexed，长度 n）：
 *   - sa[i]：排名第 i (0..n-1) 的后缀起始下标
 *   - rk[i]：后缀 s[i..n-1] 的排名 (0..n-1)
 *   - lcp[i]：排名相邻两后缀 LCP(sa[i], sa[i + 1])（0 <= i < n - 1）
 * 经典应用：
 *   - 本质不同子串个数 = n * (n + 1) / 2 - sum(lcp)
 *   - 任意两后缀 s[i..], s[j..] 的最长公共前缀 = RMQ_min(lcp[min(rk[i],rk[j]) .. max(rk[i],rk[j]) - 1])
 */
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using ll = long long;

struct SuffixArray {
    int n = 0, LOG = 0;
    std::vector<int> sa, rk, lcp;
    std::vector<std::vector<int>> st;

    SuffixArray() = default;
    explicit SuffixArray(const std::string& s) { build(s); }

    void build(const std::string& s) {
        n = (int)s.size();
        sa.resize(n);
        rk.resize(n);
        if (n == 0) return;
        if (n == 1) {
            sa[0] = rk[0] = 0;
            lcp.clear();
            return;
        }

        int m = 256;  // 初始字符集大小（ASCII）
        std::vector<int> cnt(std::max(m, n), 0), tmp(n), y(n);

        for (int i = 0; i < n; i++) rk[i] = (unsigned char)s[i], cnt[rk[i]]++;
        for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[rk[i]]] = i;

        for (int k = 1; k < n; k <<= 1) {
            // 按第二关键字排序存入 y
            int p = 0;
            for (int i = n - k; i < n; i++) y[p++] = i;
            for (int i = 0; i < n; i++) {
                if (sa[i] >= k) y[p++] = sa[i] - k;
            }
            // 按第一关键字基数排序
            std::fill(cnt.begin(), cnt.begin() + m, 0);
            for (int i = 0; i < n; i++) cnt[rk[y[i]]]++;
            for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i--) sa[--cnt[rk[y[i]]]] = y[i];

            // 重算新排名
            tmp[sa[0]] = 0;
            int classes = 1;
            for (int i = 1; i < n; i++) {
                int a = sa[i - 1], b = sa[i];
                int ra2 = (a + k < n) ? rk[a + k] : -1;
                int rb2 = (b + k < n) ? rk[b + k] : -1;
                if (rk[a] != rk[b] || ra2 != rb2) classes++;
                tmp[b] = classes - 1;
            }
            rk.swap(tmp);
            m = classes;
            if (m == n) break;  // 所有后缀排名已互不相同，提前结束
        }

        // Kasai 算法 O(n) 求相邻后缀 LCP 数组
        lcp.assign(n - 1, 0);
        for (int i = 0, h = 0; i < n; i++) {
            if (rk[i] == n - 1) { h = 0; continue; }
            int j = sa[rk[i] + 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[rk[i]] = h;
            if (h > 0) h--;
        }

        // 构建 ST 表支持 O(1) 查询任意两后缀 LCP
        int len = n - 1;
        LOG = std::__lg(std::max(1, len)) + 1;
        st.assign(LOG, std::vector<int>(len));
        for (int i = 0; i < len; i++) st[0][i] = lcp[i];
        for (int k = 1; k < LOG; k++) {
            for (int i = 0; i + (1 << k) <= len; i++) {
                st[k][i] = std::min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    // O(1) 查询后缀 s[i..] 与 s[j..] 的最长公共前缀长度
    int query_lcp(int i, int j) const {
        if (i == j) return n - i;
        int l = rk[i], r = rk[j];
        if (l > r) std::swap(l, r);
        r--;  // 查询 lcp[l..r] 最小值
        int k = std::__lg(r - l + 1);
        return std::min(st[k][l], st[k][r - (1 << k) + 1]);
    }

    // 统计本质不同子串总数
    ll count_distinct_substrings() const {
        ll total = 1LL * n * (n + 1) / 2;
        for (int h : lcp) total -= h;
        return total;
    }
};

// 例题：洛谷 P3809 【模板】后缀排序
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    if (!(std::cin >> s)) return 0;
    SuffixArray sa(s);
    for (int i = 0; i < sa.n; i++) std::cout << sa.sa[i] + 1 << " \n"[i + 1 == sa.n];
    return 0;
}
