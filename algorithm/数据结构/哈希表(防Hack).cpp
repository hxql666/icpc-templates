/*
 * 防 Hack 高速哈希表（SplitMix64 自定义哈希 + 开放寻址手写哈希表）
 * 原因：std::unordered_map 默认整数哈希在 Codeforces/ICPC 极易被构造数据卡成 O(n^2)！
 * 提供两套方案：
 *   1. CustomHash：直接给 unordered_map / __gnu_pbds::gp_hash_table 使用（一行防卡）
 *   2. FastHashMap：手写开放寻址哈希表（位运算取模 + 时间戳 O(1) 清空），常数比 unordered_map 快 5~10 倍
 */
#include <chrono>
#include <cstddef>
#include <iostream>
#include <vector>

using ll = long long;
using ull = unsigned long long;

/* ===== 方案 1：SplitMix64 防 Hack 哈希函数 ===== */
struct CustomHash {
    static ull splitmix64(ull x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    std::size_t operator()(ull x) const {
        static const ull FIXED_RANDOM =
            std::chrono::steady_clock::now().time_since_epoch().count();
        return (std::size_t)splitmix64(x + FIXED_RANDOM);
    }
};

// 用法示例：
// unordered_map<ll, int, CustomHash> mp;
// __gnu_pbds::gp_hash_table<ll, int, CustomHash> fast_mp;

/* ===== 方案 2：手写开放寻址哈希表（支持 O(1) 清空，多测神器） ===== */
template <class V = int>
struct FastHashMap {
    int cap, mask, cur_ver = 1;
    std::vector<ll> keys;
    std::vector<V> vals;
    std::vector<int> ver;
    ull salt;

    // expected_size 为预计最多插入的不同键数量，内部取 >= 2 * expected_size 的 2 的幂
    explicit FastHashMap(int expected_size = 200000) {
        cap = 1;
        while (cap < expected_size * 2) cap <<= 1;
        mask = cap - 1;
        keys.assign(cap, 0);
        vals.assign(cap, V{});
        ver.assign(cap, 0);
        salt = (ull)std::chrono::steady_clock::now().time_since_epoch().count();
    }

    // O(1) 清空整张表
    void clear() { cur_ver++; }

    inline int locate(ll key) const {
        int h = (int)(CustomHash::splitmix64((ull)key + salt) & (ull)mask);
        while (ver[h] == cur_ver && keys[h] != key) h = (h + 1) & mask;
        return h;
    }

    bool contains(ll key) const {
        return ver[locate(key)] == cur_ver;
    }

    V& operator[](ll key) {
        int h = locate(key);
        if (ver[h] != cur_ver) {
            ver[h] = cur_ver;
            keys[h] = key;
            vals[h] = V{};
        }
        return vals[h];
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    if (!(std::cin >> q)) return 0;
    FastHashMap<int> mp(q);
    while (q--) {
        char op;
        ll x;
        std::cin >> op >> x;
        if (op == 'I') mp[x] = 1;
        else std::cout << (mp.contains(x) ? "Yes\n" : "No\n");
    }
    return 0;
}
