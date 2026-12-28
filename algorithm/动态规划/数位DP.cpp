/*
 * 数位 DP（通用记忆化搜索模板）
 * 复杂度：O(位数 * 状态数 * 进制)
 * 要点：
 *   1. 查询区间 [L, R] 转化为 solve(R) - solve(L - 1)（若 L == 0 单独特判 0）
 *   2. 仅当 !limit && !lead 时读写 memo，这样多次查询（只要状态定义不变）甚至可复用 memo
 *   3. lead 处理前导零对状态的影响（如统计数字 0 出现次数、相邻差值限制等）
 */
#include <algorithm>
#include <cstring>
#include <iostream>

using ll = long long;

/* ===== 示例 1：统计 [0, n] 中数字 target 出现的总次数 ===== */
struct DigitCountDP {
    int dig[25], len = 0;
    int target = 0;
    ll memo[25][25];  // memo[pos][cnt]

    ll dfs(int pos, int cnt, bool lead, bool limit) {
        if (pos == 0) return cnt;
        if (!limit && !lead && memo[pos][cnt] != -1) return memo[pos][cnt];

        int up = limit ? dig[pos] : 9;
        ll res = 0;
        for (int d = 0; d <= up; d++) {
            bool nlead = lead && (d == 0);
            // 若仍处于前导零阶段，不计入数字 0 的出现次数
            int ncnt = cnt + (!nlead && d == target);
            res += dfs(pos - 1, ncnt, nlead, limit && (d == up));
        }

        if (!limit && !lead) memo[pos][cnt] = res;
        return res;
    }

    // 返回 [0, n] 中数字 x 出现的总次数（约定 n < 0 返回 0，数字 0 本身含 1 个 0）
    ll count_digit(ll n, int x) {
        if (n < 0) return 0;
        if (n == 0) return x == 0 ? 1 : 0;
        target = x;
        len = 0;
        ll t = n;
        while (t > 0) {
            dig[++len] = (int)(t % 10);
            t /= 10;
        }
        std::memset(memo, -1, sizeof memo);
        // dfs(len, 0, true, true) 统计的是 [1, n] 中 x 的出现次数；数字 0 额外贡献 1 个 0
        return dfs(len, 0, true, true) + (x == 0 ? 1 : 0);
    }
};

/* ===== 示例 2：通用条件计数骨架（例如：不含连续两个相同数字的整数个数） ===== */
struct NoAdjSameDP {
    int dig[25], len = 0;
    ll memo[25][11];  // memo[pos][last_digit]，不依赖具体 n，可跨查询复用

    NoAdjSameDP() { std::memset(memo, -1, sizeof memo); }

    ll dfs(int pos, int last, bool lead, bool limit) {
        if (pos == 0) return 1;
        if (!limit && !lead && memo[pos][last] != -1) return memo[pos][last];

        int up = limit ? dig[pos] : 9;
        ll res = 0;
        for (int d = 0; d <= up; d++) {
            if (!lead && d == last) continue;
            bool nlead = lead && (d == 0);
            res += dfs(pos - 1, nlead ? 10 : d, nlead, limit && (d == up));
        }

        if (!limit && !lead) memo[pos][last] = res;
        return res;
    }

    ll count_valid(ll n) {
        if (n < 0) return 0;
        len = 0;
        ll t = n;
        while (t > 0) {
            dig[++len] = (int)(t % 10);
            t /= 10;
        }
        if (len == 0) return 1;  // n == 0
        return dfs(len, 10, true, true);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    DigitCountDP solver;
    ll l, r;
    while (std::cin >> l >> r && (l || r)) {
        if (l > r) std::swap(l, r);
        for (int d = 0; d <= 9; d++) {
            std::cout << solver.count_digit(r, d) - solver.count_digit(l - 1, d)
                 << " \n"[d == 9];
        }
    }
    return 0;
}
