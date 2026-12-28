/*
 * 异或线性基（Linear Basis）+ 前缀线性基（离线/在线查询任意区间最大异或和）
 * 复杂度：
 *   - 单次插入 / 查询最大、最小、第 k 小、排名：O(64)
 *   - 合并两个线性基：O(64^2)
 *   - 前缀线性基区间 [l, r] 最大异或和：O(64)！
 * 关键修复：
 *   彻底修复旧版 get_rank 中 res = zero ? 1 : 0 后又 res |= (1ULL << i) 导致含 0 时排名错乱的 Bug！
 *   统一约定：query_kth(k) 与 get_rank(x) 均为 1-indexed（第 1 小、第 2 小...；不存在返回 0）。
 */
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <utility>
#include <vector>

using ull = unsigned long long;

/* ===== 1. 标准线性基（支持最大/最小/第 k 小/排名/合并） ===== */
struct LinearBasis {
    static constexpr int B = 63;  // 支持完整 64 位无符号整数（0..63）
    ull p[64]{};
    bool zero = false;            // 是否存在非空子集异或和为 0
    int rk = 0;                   // 基向量个数（秩）

    void clear() {
        std::memset(p, 0, sizeof p);
        zero = false;
        rk = 0;
    }

    // 普通插入（贪心上三角形式，O(64)）
    bool insert(ull x) {
        for (int i = B; i >= 0; i--) {
            if (!((x >> i) & 1ULL)) continue;
            if (p[i]) {
                x ^= p[i];
            } else {
                p[i] = x;
                rk++;
                return true;
            }
        }
        zero = true;
        return false;
    }

    // 合并另一个线性基
    void merge(const LinearBasis& o) {
        if (o.zero) zero = true;
        for (int i = B; i >= 0; i--) {
            if (o.p[i]) insert(o.p[i]);
        }
    }

    bool contains(ull x) const {
        if (x == 0) return zero;
        for (int i = B; i >= 0; i--) {
            if ((x >> i) & 1ULL) {
                if (!p[i]) return false;
                x ^= p[i];
            }
        }
        return true;
    }

    // 最大异或和（可附加初值 init，如求 max(init ^ S)）
    ull query_max(ull init = 0) const {
        ull res = init;
        for (int i = B; i >= 0; i--) {
            if ((res ^ p[i]) > res) res ^= p[i];
        }
        return res;
    }

    // 最小非空子集异或和
    ull query_min() const {
        if (zero) return 0;
        for (int i = 0; i <= B; i++) {
            if (p[i]) return p[i];
        }
        return 0;
    }

    // 构建行最简形（标准型），返回按主元位升序排列的 (基向量, 主元位) 列表
    std::vector<std::pair<ull, int>> reduced_basis() const {
        ull q[64];
        std::memcpy(q, p, sizeof p);
        for (int i = 0; i <= B; i++) {
            if (!q[i]) continue;
            for (int j = i + 1; j <= B; j++) {
                if ((q[j] >> i) & 1ULL) q[j] ^= q[i];
            }
        }
        std::vector<std::pair<ull, int>> v;
        for (int i = 0; i <= B; i++) {
            if (q[i]) v.push_back({q[i], i});
        }
        return v;
    }

    // 查询第 k 小非空子集异或和（1-indexed；越界返回 {0, false}）
    std::pair<ull, bool> query_kth(ull k) const {
        if (k == 0) return {0, false};
        auto v = reduced_basis();
        int m = (int)v.size();
        ull mask = zero ? (k - 1) : k;
        if (m < 64 && mask >= (1ULL << m)) return {0, false};
        ull res = 0;
        for (int i = 0; i < m; i++) {
            if ((mask >> i) & 1ULL) res ^= v[i].first;
        }
        return {res, true};
    }

    // 查询 x 在所有可表出非空子集异或和中的排名（1-indexed；不可表出返回 0）
    ull get_rank(ull x) const {
        if (x == 0) return zero ? 1 : 0;
        auto v = reduced_basis();
        ull mask = 0, rebuilt = 0;
        for (std::size_t i = 0; i < v.size(); i++) {
            if ((x >> v[i].second) & 1ULL) {
                mask |= (1ULL << i);
                rebuilt ^= v[i].first;
            }
        }
        if (rebuilt != x) return 0;  // x 无法由线性基表示
        return zero ? (mask + 1) : mask;
    }
};

/* ===== 2. 前缀线性基（O(64) 在线查询序列区间 [l, r] 的最大异或和） ===== */
struct PrefixLinearBasis {
    static constexpr int B = 62;
    struct State {
        ull p[63]{};
        int pos[63]{};  // pos[i]: 第 i 位基向量对应的下标位置，贪心保留最靠右的
    };
    std::vector<State> st;

    PrefixLinearBasis() { st.emplace_back(); }

    // 在末尾追加第 idx (1-indexed) 个元素 x
    void push_back(ull x) {
        State cur = st.back();
        int idx = (int)st.size();
        for (int i = B; i >= 0; i--) {
            if (!((x >> i) & 1ULL)) continue;
            if (!cur.p[i]) {
                cur.p[i] = x;
                cur.pos[i] = idx;
                break;
            }
            // 贪心把更靠右的元素留在高位
            if (cur.pos[i] < idx) {
                std::swap(cur.p[i], x);
                std::swap(cur.pos[i], idx);
            }
            x ^= cur.p[i];
        }
        st.push_back(cur);
    }

    // 查询闭区间 [l, r] (1-indexed) 内任意子集异或最大值
    ull query_max(int l, int r, ull init = 0) const {
        const State& s = st[r];
        ull res = init;
        for (int i = B; i >= 0; i--) {
            if (s.pos[i] >= l && (res ^ s.p[i]) > res) {
                res ^= s.p[i];
            }
        }
        return res;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    LinearBasis lb;
    for (int i = 0; i < n; i++) {
        ull x;
        std::cin >> x;
        lb.insert(x);
    }
    std::cout << lb.query_max() << '\n';
    return 0;
}
