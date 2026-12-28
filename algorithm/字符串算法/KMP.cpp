/*
 * KMP 算法（前缀函数 pi 数组）
 * 复杂度：O(n + m)
 * 定义：pi[i] 为 s[0..i] 的最长相等真前后缀长度（Border 长度），0-indexed
 * 常用结论：
 *   1. 字符串 s 的最小循环周期为 n - pi[n - 1]（当 n % (n - pi[n - 1]) == 0 时为整周期）
 *   2. 沿 len = pi[len - 1] 不断跳动即可遍历 s 的全部 Border 长度
 */
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> prefix_function(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> pi(n, 0);
    for (int i = 1, j = 0; i < n; i++) {
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// 在文本串 text 中查找模式串 pat 的所有出现起始位置（0-indexed）
std::vector<int> kmp_find_all(const std::string& text, const std::string& pat) {
    std::vector<int> pos;
    if (pat.empty()) return pos;
    auto pi = prefix_function(pat);
    int m = (int)pat.size();
    for (int i = 0, j = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) j++;
        if (j == m) {
            pos.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return pos;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text, pat;
    if (!(std::cin >> text >> pat)) return 0;
    auto matches = kmp_find_all(text, pat);
    for (int p : matches) std::cout << p + 1 << '\n';  // 洛谷 P3375 输出 1-indexed 位置
    auto pi = prefix_function(pat);
    for (std::size_t i = 0; i < pi.size(); i++) {
        std::cout << pi[i] << " \n"[i + 1 == pi.size()];
    }
    return 0;
}
