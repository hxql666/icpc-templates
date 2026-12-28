/*
 * 二分与三分查找（Binary Search & Ternary Search）
 * 复杂度：O(log V)
 * 要点：
 *   1. 整数二分用 l + (r - l) / 2 避免负数与加法溢出
 *   2. 实数二分/三分固定迭代次数（如 100 次），彻底避免精度不足导致的死循环
 */
#include <iostream>
#include <vector>

using ll = long long;

// 1. 整数二分：找 [l, r] 中第一个满足 check(x) == true 的位置（左边界）
// 若可能无解，可将 r 设为 r_max + 1，最终若 l == r_max + 1 表示无解
template <class F>
ll first_true(ll l, ll r, F check) {
    while (l < r) {
        ll mid = l + (r - l) / 2;
        if (check(mid)) r = mid;
        else l = mid + 1;
    }
    return l;
}

// 2. 整数二分：找 [l, r] 中最后一个满足 check(x) == true 的位置（右边界）
template <class F>
ll last_true(ll l, ll r, F check) {
    while (l < r) {
        ll mid = l + (r - l + 1) / 2;
        if (check(mid)) l = mid;
        else r = mid - 1;
    }
    return l;
}

// 3. 实数二分：找 [l, r] 中第一个满足 check(x) == true 的分界点
// 固定迭代 100 次，精度达到 (r - l) / 2^100
template <class F>
double real_binary_search(double l, double r, F check, int iter = 100) {
    for (int i = 0; i < iter; i++) {
        double mid = (l + r) * 0.5;
        if (check(mid)) r = mid;
        else l = mid;
    }
    return (l + r) * 0.5;
}

// 4. 实数三分：求单峰函数 f(x) 在 [l, r] 上的最大值点（求最小值改为 f(m1) > f(m2)）
template <class F>
double real_ternary_max(double l, double r, F f, int iter = 100) {
    for (int i = 0; i < iter; i++) {
        double m1 = l + (r - l) / 3.0;
        double m2 = r - (r - l) / 3.0;
        if (f(m1) < f(m2)) l = m1;
        else r = m2;
    }
    return (l + r) * 0.5;
}

// 5. 整数三分：求单峰函数 f(x) 在 [l, r] 上的最大值点（允许相邻平台时需注意）
template <class F>
ll int_ternary_max(ll l, ll r, F f) {
    while (r - l >= 3) {
        ll m1 = l + (r - l) / 3;
        ll m2 = r - (r - l) / 3;
        if (f(m1) < f(m2)) l = m1;
        else r = m2;
    }
    ll best = l;
    for (ll x = l + 1; x <= r; x++) {
        if (f(x) > f(best)) best = x;
    }
    return best;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<ll> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    ll target;
    std::cin >> target;

    ll pos = first_true(0, n, [&](ll i) { return a[i] >= target; });
    std::cout << pos << '\n';
    return 0;
}
