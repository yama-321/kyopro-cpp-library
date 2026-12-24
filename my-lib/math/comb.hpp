#ifndef COMB_HPP
#define COMB_HPP

#include <cassert>
#include <numeric>
#include <type_traits>
#include <vector>

/**
 * @brief 二項係数・順列・階乗（型宣言＋動的拡張方式）
 * @note  modint 等の非整数型では階乗・逆元テーブルを必要に応じて動的拡張し、
 *        long long 等の組み込み整数型では std::gcd で約分しながら直接計算する。
 *
 * ```cpp
 * Comb<mint> c;             // modint で宣言（long long なら Comb<long long> c;）
 * mint a = c.comb(10, 3);   // nCr（足りない分だけ自動で階乗を増やす）
 * mint p = c.perm(10, 3);   // nPr
 * mint h = c.homo(10, 3);   // nHr（重複組み合わせ）
 * mint f = c.fact(10);      // n!
 * mint inv = c.ifact(10);   // (n!)^(-1)
 * ```
 */
template <typename T>
struct Comb {
 private:
  template <typename U, typename = void>
  struct has_mod : std::false_type {};

  template <typename U>
  struct has_mod<U, std::void_t<decltype(U::mod())>> : std::true_type {};

  mutable std::vector<T> _fact = {T(1)};
  mutable std::vector<T> _ifact = {T(1)};
  mutable int _mod = []() {
    if constexpr (has_mod<T>::value) {
      return static_cast<int>(T::mod());
    } else {
      return 0;
    }
  }();

  void sync_mod() const {
    if constexpr (has_mod<T>::value) {
      int cur_mod = static_cast<int>(T::mod());
      if (_mod != cur_mod) {
        _mod = cur_mod;
        _fact = {T(1)};
        _ifact = {T(1)};
      }
    }
  }

  void extend(int n) const {
    sync_mod();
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
  /**
   * @brief Comb を構築する
   * @note  modint 等の非整数型で n > 0 を指定するとサイズ n まで事前計算する。
   *
   * ```cpp
   * Comb<mint> c;          // 動的拡張
   * Comb<mint> c2(200000); // サイズ 200000 まで事前確保
   * ```
   */
  Comb(long long n = 0) {
    if constexpr (!std::is_integral_v<T>) {
      if (n > 0) extend(static_cast<int>(n));
    }
  }

  /**
   * @brief 二項係数 nCr を返す
   * @note  r < 0 または n < r の場合は 0 を返す。
   *
   * ```cpp
   * auto a = c.comb(10, 3);  // 120
   * ```
   */
  T comb(long long n, long long r) const {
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

  /**
   * @brief 順列 nPr を返す
   * @note  r < 0 または n < r の場合は 0 を返す。
   *
   * ```cpp
   * auto p = c.perm(10, 3);  // 720
   * ```
   */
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

  /**
   * @brief 重複組み合わせ nHr = (n + r - 1)Cr を返す
   * @note  n == 0 && r == 0 なら 1、n <= 0 または r < 0 なら 0 を返す。
   *
   * ```cpp
   * auto h = c.homo(10, 3);  // 220 (12C3)
   * ```
   */
  T homo(long long n, long long r) const {
    if (n == 0 && r == 0) return T(1);
    if (n <= 0 || r < 0) return T(0);
    return comb(n + r - 1, r);
  }

  /**
   * @brief 階乗 n! を返す
   * @note  n >= 0 であること。
   *
   * ```cpp
   * auto f = c.fact(5);  // 120
   * ```
   */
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

  /**
   * @brief 階乗の逆元 (n!)^(-1) を返す（modint 用）
   * @note  n >= 0 であること。組み込み整数型では使用不可。
   *
   * ```cpp
   * auto inv = c.ifact(5);
   * ```
   */
  T ifact(long long n) const {
    assert(n >= 0);
    static_assert(!std::is_integral_v<T>, "ifact requires a modular type");
    int ni = static_cast<int>(n);
    extend(ni);
    return _ifact[ni];
  }
};

#endif  // COMB_HPP
