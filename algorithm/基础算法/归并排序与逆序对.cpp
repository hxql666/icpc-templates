/*
 * 归并排序与逆序对计数
 * 复杂度：时间 O(n log n)，空间 O(n)
 * 说明：常规排序直接用 std::sort / std::stable_sort；
 *       求第 k 小用 std::nth_element (期望 O(n))；
 *       归并排序在竞赛中主要用于统计逆序对及分治思想（如 CDQ 分治）。
 */
#include <iostream>
#include <vector>

using ll = long long;

// 归并排序区间 [l, r]，同时返回该区间内的逆序对个数（满足 i < j 且 a[i] > a[j]）
ll merge_sort(std::vector<int>& a, std::vector<int>& tmp, int l, int r) {
    if (l >= r) return 0;
    int mid = l + (r - l) / 2;
    ll inv = merge_sort(a, tmp, l, mid) + merge_sort(a, tmp, mid + 1, r);

    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            // a[i..mid] 均大于 a[j]，产生 mid - i + 1 个逆序对
            inv += (mid - i + 1);
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int p = l; p <= r; p++) a[p] = tmp[p];
    return inv;
}

ll count_inversions(std::vector<int> a) {
    if (a.empty()) return 0;
    std::vector<int> tmp(a.size());
    return merge_sort(a, tmp, 0, (int)a.size() - 1);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    std::cout << count_inversions(a) << '\n';
    return 0;
}
