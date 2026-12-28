/*
 * Manacher 马拉车算法（线性求所有回文子串）
 * 复杂度：时间 O(n)，空间 O(n)
 * 定义（0-indexed）：
 *   - d1[i]：以 i 为中心的奇数长度回文半径（含中心），覆盖 s[i - d1[i] + 1 .. i + d1[i] - 1]
 *   - d2[i]：以 (i-1, i) 间隙为中心的偶数长度回文半径，覆盖 s[i - d2[i] .. i + d2[i] - 1]
 * 亮点：封装 O(1) 判断任意子串 s[l..r] 是否为回文串的 is_palindrome(l, r) 接口！
 */
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using ll = long long;

struct Manacher {
    int n = 0;
    std::vector<int> d1, d2;

    explicit Manacher(const std::string& s) { build(s); }

    void build(const std::string& s) {
        n = (int)s.size();
        d1.assign(n, 0);
        d2.assign(n, 0);
        // 奇数回文
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 1 : std::min(d1[l + r - i], r - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            d1[i] = k--;
            if (i + k > r) l = i - k, r = i + k;
        }
        // 偶数回文
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 : std::min(d2[l + r - i + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
            d2[i] = k--;
            if (i + k > r) l = i - k - 1, r = i + k;
        }
    }

    // O(1) 判断闭区间 s[l..r] (0-indexed) 是否为回文串
    bool is_palindrome(int l, int r) const {
        int len = r - l + 1;
        int mid = (l + r + 1) >> 1;
        if (len & 1) return d1[mid] * 2 - 1 >= len;
        return d2[mid] * 2 >= len;
    }

    int max_len() const {
        int mx = 0;
        for (int i = 0; i < n; i++) {
            mx = std::max(mx, 2 * d1[i] - 1);
            mx = std::max(mx, 2 * d2[i]);
        }
        return mx;
    }

    ll count_palindromes() const {
        ll cnt = 0;
        for (int i = 0; i < n; i++) cnt += d1[i] + d2[i];
        return cnt;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    if (!(std::cin >> s)) return 0;
    Manacher m(s);
    std::cout << m.max_len() << ' ' << m.count_palindromes() << '\n';
    return 0;
}
