/*
 * 高精度整数（压 9 位，支持负数与四则运算）
 * 复杂度：加减 O(n)，乘法 O(n*m)，高除低 O(n)，高除高 O(n*m*log(BASE))
 * 说明：BASE = 1e9（每块存 9 位十进制），常数比逐位高精度快 50 倍以上。
 */
#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using ll = long long;

struct BigInt {
    static constexpr int BASE = 1000000000;
    static constexpr int WIDTH = 9;

    int sign = 1;      // 1 表示非负，-1 表示负
    std::vector<int> a;     // 小端存储，a[0] 为最低 9 位；0 表示为空 vector

    BigInt(ll v = 0) { *this = v; }
    BigInt(const std::string& s) { read(s); }

    bool is_zero() const { return a.empty(); }

    void trim() {
        while (!a.empty() && a.back() == 0) a.pop_back();
        if (a.empty()) sign = 1;
    }

    BigInt& operator=(ll v) {
        a.clear();
        sign = 1;
        if (v < 0) {
            sign = -1;
            // 防止 v == LLONG_MIN 时 -v 溢出
            unsigned long long uv = -(unsigned long long)v;
            while (uv > 0) {
                a.push_back((int)(uv % BASE));
                uv /= BASE;
            }
        } else {
            while (v > 0) {
                a.push_back((int)(v % BASE));
                v /= BASE;
            }
        }
        return *this;
    }

    void read(const std::string& s) {
        sign = 1;
        a.clear();
        int pos = 0;
        while (pos < (int)s.size() && (s[pos] == '-' || s[pos] == '+')) {
            if (s[pos] == '-') sign = -sign;
            pos++;
        }
        for (int i = (int)s.size() - 1; i >= pos; i -= WIDTH) {
            int x = 0;
            for (int j = std::max(pos, i - WIDTH + 1); j <= i; j++) {
                x = x * 10 + (s[j] - '0');
            }
            a.push_back(x);
        }
        trim();
    }

    std::string to_string() const {
        if (a.empty()) return "0";
        std::ostringstream oss;
        if (sign == -1) oss << '-';
        oss << a.back();
        for (int i = (int)a.size() - 2; i >= 0; i--) {
            oss << std::setw(WIDTH) << std::setfill('0') << a[i];
        }
        return oss.str();
    }

    BigInt operator-() const {
        BigInt res = *this;
        if (!res.is_zero()) res.sign = -res.sign;
        return res;
    }

    BigInt abs() const {
        BigInt res = *this;
        res.sign = 1;
        return res;
    }

    static int abs_cmp(const BigInt& x, const BigInt& y) {
        if (x.a.size() != y.a.size()) return x.a.size() < y.a.size() ? -1 : 1;
        for (int i = (int)x.a.size() - 1; i >= 0; i--) {
            if (x.a[i] != y.a[i]) return x.a[i] < y.a[i] ? -1 : 1;
        }
        return 0;
    }

    static int cmp(const BigInt& x, const BigInt& y) {
        if (x.sign != y.sign) return x.sign < y.sign ? -1 : 1;
        return x.sign * abs_cmp(x, y);
    }

    bool operator<(const BigInt& o) const { return cmp(*this, o) < 0; }
    bool operator>(const BigInt& o) const { return cmp(*this, o) > 0; }
    bool operator<=(const BigInt& o) const { return cmp(*this, o) <= 0; }
    bool operator>=(const BigInt& o) const { return cmp(*this, o) >= 0; }
    bool operator==(const BigInt& o) const { return cmp(*this, o) == 0; }
    bool operator!=(const BigInt& o) const { return cmp(*this, o) != 0; }

    static BigInt abs_add(const BigInt& x, const BigInt& y) {
        BigInt res;
        int n = (int)std::max(x.a.size(), y.a.size());
        res.a.resize(n);
        int carry = 0;
        for (int i = 0; i < n; i++) {
            ll cur = carry;
            if (i < (int)x.a.size()) cur += x.a[i];
            if (i < (int)y.a.size()) cur += y.a[i];
            if (cur >= BASE) {
                res.a[i] = (int)(cur - BASE);
                carry = 1;
            } else {
                res.a[i] = (int)cur;
                carry = 0;
            }
        }
        if (carry) res.a.push_back(carry);
        return res;
    }

    // 要求 |x| >= |y|
    static BigInt abs_sub(const BigInt& x, const BigInt& y) {
        BigInt res = x;
        res.sign = 1;
        int borrow = 0;
        for (std::size_t i = 0; i < y.a.size() || borrow; i++) {
            int cur = res.a[i] - borrow - (i < y.a.size() ? y.a[i] : 0);
            if (cur < 0) {
                cur += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            res.a[i] = cur;
        }
        res.trim();
        return res;
    }

    BigInt operator+(const BigInt& o) const {
        if (sign == o.sign) {
            BigInt res = abs_add(*this, o);
            res.sign = sign;
            res.trim();
            return res;
        }
        if (abs_cmp(*this, o) >= 0) {
            BigInt res = abs_sub(*this, o);
            res.sign = sign;
            res.trim();
            return res;
        } else {
            BigInt res = abs_sub(o, *this);
            res.sign = o.sign;
            res.trim();
            return res;
        }
    }

    BigInt operator-(const BigInt& o) const { return *this + (-o); }

    // 高精 * 低精（|v| <= 2e9）
    BigInt operator*(int v) const {
        if (is_zero() || v == 0) return BigInt(0);
        BigInt res;
        res.sign = sign * (v < 0 ? -1 : 1);
        ll mv = v < 0 ? -(ll)v : (ll)v;
        res.a.resize(a.size());
        ll carry = 0;
        for (std::size_t i = 0; i < a.size(); i++) {
            ll cur = carry + (ll)a[i] * mv;
            res.a[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) {
            res.a.push_back((int)(carry % BASE));
            carry /= BASE;
        }
        res.trim();
        return res;
    }

    // 高精 * 高精
    BigInt operator*(const BigInt& o) const {
        if (is_zero() || o.is_zero()) return BigInt(0);
        BigInt res;
        res.sign = sign * o.sign;
        res.a.assign(a.size() + o.a.size(), 0);
        for (std::size_t i = 0; i < a.size(); i++) {
            ll carry = 0;
            for (std::size_t j = 0; j < o.a.size() || carry; j++) {
                ll cur = res.a[i + j] + carry + (j < o.a.size() ? (ll)a[i] * o.a[j] : 0);
                res.a[i + j] = (int)(cur % BASE);
                carry = cur / BASE;
            }
        }
        res.trim();
        return res;
    }

    // 高精 / 低精（返回 {商, 余数}，余数符号与被除数一致，要求 v != 0）
    static std::pair<BigInt, int> divmod_int(const BigInt& x, int v) {
        int s = (v < 0 ? -1 : 1);
        ll mv = v < 0 ? -(ll)v : (ll)v;
        BigInt q;
        q.sign = x.sign * s;
        q.a.resize(x.a.size());
        ll rem = 0;
        for (int i = (int)x.a.size() - 1; i >= 0; i--) {
            ll cur = rem * BASE + x.a[i];
            q.a[i] = (int)(cur / mv);
            rem = cur % mv;
        }
        q.trim();
        return {q, (int)(rem * x.sign)};
    }

    // 高精 / 高精（向零截断，返回 {商, 余数}，要求 y != 0）
    static std::pair<BigInt, BigInt> divmod(const BigInt& x, const BigInt& y) {
        BigInt ax = x.abs(), ay = y.abs();
        if (ax < ay) return {BigInt(0), x};
        BigInt q, rem;
        q.a.assign(ax.a.size(), 0);
        for (int i = (int)ax.a.size() - 1; i >= 0; i--) {
            if (!rem.is_zero()) rem.a.insert(rem.a.begin(), ax.a[i]);
            else if (ax.a[i] != 0) rem.a.push_back(ax.a[i]);

            int l = 0, r = BASE - 1, best = 0;
            if (rem >= ay) {
                // 用前两位估算上界缩小二分范围，极大加速试商
                ll top_rem = rem.a.back();
                if (rem.a.size() > ay.a.size()) {
                    top_rem = top_rem * BASE + rem.a[rem.a.size() - 2];
                }
                ll top_y = ay.a.back();
                l = (int)std::max(0LL, top_rem / (top_y + 1));
                r = (int)std::min((ll)BASE - 1, (top_rem + 1) / top_y);
                while (l <= r) {
                    int mid = l + (r - l) / 2;
                    if (ay * mid <= rem) {
                        best = mid;
                        l = mid + 1;
                    } else {
                        r = mid - 1;
                    }
                }
                rem = rem - ay * best;
            }
            q.a[i] = best;
        }
        q.sign = x.sign * y.sign;
        q.trim();
        rem.sign = x.sign;
        rem.trim();
        return {q, rem};
    }

    BigInt operator/(const BigInt& o) const { return divmod(*this, o).first; }
    BigInt operator%(const BigInt& o) const { return divmod(*this, o).second; }

    friend std::istream& operator>>(std::istream& is, BigInt& x) {
        std::string s;
        if (is >> s) x.read(s);
        return is;
    }
    friend std::ostream& operator<<(std::ostream& os, const BigInt& x) {
        return os << x.to_string();
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    BigInt a, b;
    if (!(std::cin >> a >> b)) return 0;
    std::cout << a + b << '\n' << a - b << '\n' << a * b << '\n';
    if (!b.is_zero()) std::cout << a / b << '\n' << a % b << '\n';
    return 0;
}
