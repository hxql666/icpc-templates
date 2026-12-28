/*
 * 常用基础技巧：离散化、__int128 读写、fread 极速快读、二维前缀和与二维差分
 * 适用场景：卡常 I/O、大整数防溢出、坐标压缩与静态矩阵维护
 */
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

using ll = long long;
using i128 = __int128_t;

/* ===== 1. fread 极速快读（读入百万级整数首选，不能与 cin/scanf 混用） ===== */
struct FastReader {
    static constexpr int BUF = 1 << 20;
    char buf[BUF], *p1 = buf, *p2 = buf;

    inline char gc() {
        if (p1 == p2) {
            p2 = (p1 = buf) + std::fread(buf, 1, BUF, stdin);
            if (p1 == p2) return EOF;
        }
        return *p1++;
    }

    template <class T>
    bool read(T& x) {
        x = 0;
        int sgn = 1;
        char c = gc();
        while (c != EOF && c != '-' && !std::isdigit((unsigned char)c)) c = gc();
        if (c == EOF) return false;
        if (c == '-') sgn = -1, c = gc();
        while (std::isdigit((unsigned char)c)) {
            x = x * 10 + (c - '0');
            c = gc();
        }
        x *= sgn;
        return true;
    }
};

/* ===== 2. __int128 输入输出 ===== */
i128 read_i128() {
    std::string s;
    std::cin >> s;
    i128 x = 0;
    int sgn = 1, i = 0;
    if (!s.empty() && s[0] == '-') sgn = -1, i = 1;
    for (; i < (int)s.size(); i++) x = x * 10 + (s[i] - '0');
    return x * sgn;
}

void print_i128(i128 x) {
    if (x == 0) { std::cout << '0'; return; }
    if (x < 0) { std::cout << '-'; x = -x; }
    std::string s;
    while (x > 0) {
        s.push_back(char('0' + int(x % 10)));
        x /= 10;
    }
    std::reverse(s.begin(), s.end());
    std::cout << s;
}

/* ===== 3. 离散化（1-indexed） ===== */
template <class T>
struct Discretizer {
    std::vector<T> vals;
    void add(T x) { vals.push_back(x); }
    void build() {
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    }
    // 返回 x 的 1-indexed 排名（保证 x 在 vals 中）
    int id(T x) const {
        return (int)(std::lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
    }
    int size() const { return (int)vals.size(); }
};

/* ===== 4. 二维前缀和 & 二维差分（1-indexed） ===== */
struct Grid2D {
    int n, m;
    std::vector<std::vector<ll>> s;
    Grid2D(int n, int m) : n(n), m(m), s(n + 2, std::vector<ll>(m + 2, 0)) {}

    // 差分模式：给子矩阵 [x1..x2, y1..y2] 全部加 v
    void add_rect(int x1, int y1, int x2, int y2, ll v) {
        s[x1][y1] += v;
        s[x2 + 1][y1] -= v;
        s[x1][y2 + 1] -= v;
        s[x2 + 1][y2 + 1] += v;
    }

    // 原地做二维前缀和（差分还原或前缀和预处理）
    void build_prefix() {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
    }

    // 前缀和模式：查询子矩阵 [x1..x2, y1..y2] 的和
    ll query_rect(int x1, int y1, int x2, int y2) const {
        return s[x2][y2] - s[x1 - 1][y2] - s[x2][y1 - 1] + s[x1 - 1][y1 - 1];
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Discretizer<int> dc;
    std::vector<int> a = {100, -5, 100, 42};
    for (int x : a) dc.add(x);
    dc.build();
    for (int x : a) std::cout << dc.id(x) << ' ';
    std::cout << '\n';
    return 0;
}
