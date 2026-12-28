/*
 * 双模字符串哈希（随机底数 + 双大素数，彻底防 Thue-Morse / 生日攻击 Hack）
 * 复杂度：预处理 O(n)，单次子串哈希查询 / 拼串哈希均为 O(1)
 * 约定：对外接口采用 0-indexed 闭区间 [l, r]
 */
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using ll = long long;
using ull = unsigned long long;

struct StringHash {
    static constexpr ll M1 = 1000000007LL;
    static constexpr ll M2 = 1000000009LL;
    static ll B1, B2;

    static void init_bases() {
        if (B1 != 0) return;
        std::mt19937_64 rng((std::uint64_t)std::chrono::steady_clock::now().time_since_epoch().count());
        B1 = 131 + (ll)(rng() % 1000000);
        B2 = 13331 + (ll)(rng() % 1000000);
    }

    int n = 0;
    std::vector<ll> h1, h2, p1, p2;

    StringHash() = default;
    explicit StringHash(const std::string& s) { build(s); }

    void build(const std::string& s) {
        init_bases();
        n = (int)s.size();
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            unsigned char c = (unsigned char)s[i];
            p1[i + 1] = p1[i] * B1 % M1;
            p2[i + 1] = p2[i] * B2 % M2;
            h1[i + 1] = (h1[i] * B1 + c + 1) % M1;
            h2[i + 1] = (h2[i] * B2 + c + 1) % M2;
        }
    }

    // 获取闭区间 s[l..r] (0-indexed) 的双哈希，打包为单个 uint64_t 便于直接比较和塞进哈希表
    ull get(int l, int r) const {
        ll v1 = (h1[r + 1] - h1[l] * p1[r - l + 1]) % M1;
        if (v1 < 0) v1 += M1;
        ll v2 = (h2[r + 1] - h2[l] * p2[r - l + 1]) % M2;
        if (v2 < 0) v2 += M2;
        return ((ull)v1 << 32) | (ull)v2;
    }

    // 拼接两个子串的哈希：hash(A + B)，需传入 B 的长度 lenB
    ull concat(ull hashA, ull hashB, int lenB) const {
        ll a1 = (ll)(hashA >> 32), a2 = (ll)(hashA & 0xffffffffULL);
        ll b1 = (ll)(hashB >> 32), b2 = (ll)(hashB & 0xffffffffULL);
        ll c1 = (a1 * p1[lenB] + b1) % M1;
        ll c2 = (a2 * p2[lenB] + b2) % M2;
        return ((ull)c1 << 32) | (ull)c2;
    }

    // 二分求同一串两个后缀 s[i..] 与 s[j..] 的最长公共前缀 LCP，O(log n)
    int lcp(int i, int j) const {
        int l = 0, r = n - std::max(i, j);
        while (l < r) {
            int mid = (l + r + 1) >> 1;
            if (get(i, i + mid - 1) == get(j, j + mid - 1)) l = mid;
            else r = mid - 1;
        }
        return l;
    }
};

ll StringHash::B1 = 0;
ll StringHash::B2 = 0;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    int q;
    if (!(std::cin >> s >> q)) return 0;
    StringHash sh(s);
    while (q--) {
        int l1, r1, l2, r2;  // 1-indexed 输入转 0-indexed
        std::cin >> l1 >> r1 >> l2 >> r2;
        std::cout << (sh.get(l1 - 1, r1 - 1) == sh.get(l2 - 1, r2 - 1) ? "Yes\n" : "No\n");
    }
    return 0;
}
