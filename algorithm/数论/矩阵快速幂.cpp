/*
 * 矩阵快速幂（加速线性递推 / 定长路径计数 / 图上 k 步转移）
 * 复杂度：O(n^3 log k)（n 为矩阵维数，k 为幂次）
 * 优化：内层循环采用 i-k-j 顺序提升 Cache 命中率，并对 A[i][k] == 0 剪枝
 */
#include <iostream>
#include <vector>

using ll = long long;
constexpr ll MOD = 1000000007LL;

struct Matrix {
    int n, m;
    std::vector<std::vector<ll>> a;

    Matrix(int n = 0, int m = 0, ll val = 0) : n(n), m(m), a(n, std::vector<ll>(m, val)) {}

    static Matrix identity(int n) {
        Matrix I(n, n, 0);
        for (int i = 0; i < n; i++) I.a[i][i] = 1;
        return I;
    }

    Matrix operator*(const Matrix& o) const {
        Matrix res(n, o.m, 0);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                if (a[i][k] == 0) continue;
                ll aik = a[i][k];
                for (int j = 0; j < o.m; j++) {
                    res.a[i][j] = (res.a[i][j] + aik * o.a[k][j]) % MOD;
                }
            }
        }
        return res;
    }

    Matrix pow(ll exp) const {
        Matrix res = identity(n), base = *this;
        while (exp > 0) {
            if (exp & 1) res = res * base;
            base = base * base;
            exp >>= 1;
        }
        return res;
    }
};

// 例题：洛谷 P3390 【模板】矩阵快速幂
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    ll k;
    if (!(std::cin >> n >> k)) return 0;
    Matrix A(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            std::cin >> A.a[i][j];
            A.a[i][j] = (A.a[i][j] % MOD + MOD) % MOD;
        }
    Matrix R = A.pow(k);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            std::cout << R.a[i][j] << " \n"[j + 1 == n];
    return 0;
}
