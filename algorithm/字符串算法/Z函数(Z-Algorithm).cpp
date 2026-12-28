/*
 * Z 函数 / 扩展 KMP（Z-Algorithm）
 * 复杂度：O(n)
 * 定义：z[i] = LCP(s, s[i..n-1])（s 与其第 i 个后缀的最长公共前缀长度，约定 z[0] = n）
 * 常用用法：
 *   1. 字符串匹配：构造 pat + '#' + text，z[i] == pat.size() 处即为完全匹配
 *   2. 扩展 KMP：求文本串 text 的每个后缀与模式串 pat 的 LCP（ext_kmp）
 */
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> z_function(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> z(n, 0);
    if (n == 0) return z;
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i <= r) z[i] = std::min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
    return z;
}

// 扩展 KMP：返回数组 p，p[i] = LCP(text[i..], pat)
std::vector<int> ext_kmp(const std::string& text, const std::string& pat) {
    auto z = z_function(pat);
    int n = (int)text.size(), m = (int)pat.size();
    std::vector<int> p(n, 0);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        if (i <= r) p[i] = std::min(r - i + 1, z[i - l]);
        while (p[i] < m && i + p[i] < n && pat[p[i]] == text[i + p[i]]) p[i]++;
        if (i + p[i] - 1 > r) l = i, r = i + p[i] - 1;
    }
    return p;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    if (!(std::cin >> s)) return 0;
    auto z = z_function(s);
    for (std::size_t i = 0; i < z.size(); i++) {
        std::cout << z[i] << " \n"[i + 1 == z.size()];
    }
    return 0;
}
