#ifndef COMB_HPP
#define COMB_HPP

#include <cassert>
#include <numeric>
#include <type_traits>
#include <vector>

/**
 * @brief 二項係数・順列・階乗（型宣言＋動的拡張方式）
 *
 * Usage:
 *   Comb<mint> comb;            // modint で宣言（long long なら Comb<long long> comb;）
 *   mint a = comb(10, 3);       // nCr（足りない分だけ自動で階乗を増やす）
 *   mint p = comb.perm(10, 3);  // nPr
 *   mint h = comb.homo(10, 3);  // nHr（重複組み合わせ）
 *   mint f = comb.fact(10);     // n!
 *   mint inv = comb.ifact(10);  // (n!)^(-1)
 */
template <typename T>
struct Comb {
 private:
  mutable std::vector<T> _fact = {T(1)};
  mutable std::vector<T> _ifact = {T(1)};

  void extend(int n) const {
    int cur = static_cast<int>(_fact.size());
    if (n < cur) return;
    _fact.resize(n + 1);
    _ifact.resize(n + 1);
    for (int i = cur; i <= n; ++i) {
      _fact[i] = _fact[i - 1] * i;
    }
    _ifact[n] = T(1) / _fact[n];
    for (int i = n; i > cur; --i) {
      _ifact[i - 1] = _ifact[i] * i;
    }
  }

 public:
  Comb(int n = 0) {
    if constexpr (!std::is_integral_v<T>) {
      if (n > 0) extend(n);
    }
  }

  /// 二項係数 nCr
  T operator()(long long n, long long r) const {
    if (r < 0 || n < r) return T(0);
    if constexpr (std::is_integral_v<T>) {
      if (r > n - r) r = n - r;
      T res = 1;
      for (long long i = 1; i <= r; ++i) {
        long long a = n - i + 1;
        long long b = i;
        long long g = std::gcd(a, b);
        a /= g;
        b /= g;
        res = (res / static_cast<T>(b)) * static_cast<T>(a);
      }
      return res;
    } else {
      int ni = static_cast<int>(n);
      int ri = static_cast<int>(r);
      extend(ni);
      return _fact[ni] * _ifact[ri] * _ifact[ni - ri];
    }
  }

  /// 順列 nPr
  T perm(long long n, long long r) const {
    if (r < 0 || n < r) return T(0);
    if constexpr (std::is_integral_v<T>) {
      T res = 1;
      for (long long i = 0; i < r; ++i) res *= static_cast<T>(n - i);
      return res;
    } else {
      int ni = static_cast<int>(n);
      int ri = static_cast<int>(r);
      extend(ni);
      return _fact[ni] * _ifact[ni - ri];
    }
  }

  /// 重複組み合わせ nHr = (n + r - 1)Cr
  T homo(long long n, long long r) const {
    if (n == 0 && r == 0) return T(1);
    if (n <= 0 || r < 0) return T(0);
    return (*this)(n + r - 1, r);
  }

  /// 階乗 n!
  T fact(long long n) const {
    assert(n >= 0);
    if constexpr (std::is_integral_v<T>) {
      T res = 1;
      for (long long i = 2; i <= n; ++i) res *= static_cast<T>(i);
      return res;
    } else {
      int ni = static_cast<int>(n);
      extend(ni);
      return _fact[ni];
    }
  }

  /// 階乗の逆元 (n!)^(-1) （modint 用）
  T ifact(long long n) const {
    assert(n >= 0);
    static_assert(!std::is_integral_v<T>, "ifact requires a modular type");
    int ni = static_cast<int>(n);
    extend(ni);
    return _ifact[ni];
  }
};

#endif  // COMB_HPP