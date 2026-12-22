#ifndef COMB_HPP
#define COMB_HPP

#include <cassert>
#include <numeric>
#include <type_traits>
#include <vector>

/**
 * @brief 二項係数・順列・階乗（型宣言＋動的拡張方式）
 *
 * ```cpp
 * // 簡易インターフェース（グローバル・関数内のどちらでも宣言可能）
 * comb_init(mint998);           // 事前確保サイズ指定: comb_init(mint998, 200000);
 * auto a = comb(10, 3);         // nCr（足りない分だけ自動で階乗を増やす）
 * auto p = perm(10, 3);         // nPr
 * auto h = homo(10, 3);         // nHr（重複組み合わせ）
 * auto f = fact(10);            // n!
 * auto inv = ifact(10);         // (n!)^(-1)（modint 用）
 *
 * // 複数の型を同時に使いたい場合は Comb<T> を直接宣言可能
 * Comb<long long> comb_ll;
 * long long v = comb_ll(60, 30);
 * ```
 */
template <typename T, typename = void>
struct _comb_has_mod : std::false_type {};

template <typename T>
struct _comb_has_mod<T, std::void_t<decltype(T::mod())>> : std::true_type {};

template <typename T>
struct Comb {
 private:
  mutable std::vector<T> _fact = {T(1)};
  mutable std::vector<T> _ifact = {T(1)};
  mutable int _mod = []() {
    if constexpr (_comb_has_mod<T>::value) {
      return static_cast<int>(T::mod());
    } else {
      return 0;
    }
  }();

  void sync_mod() const {
    if constexpr (_comb_has_mod<T>::value) {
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

#define _COMB_INIT_IMPL(T, n)                                                \
  static Comb<T> _comb_inst(n);                                              \
  [[maybe_unused]] auto comb = [](long long _n, long long _r) {              \
    return _comb_inst(_n, _r);                                               \
  };                                                                         \
  [[maybe_unused]] auto perm = [](long long _n, long long _r) {              \
    return _comb_inst.perm(_n, _r);                                          \
  };                                                                         \
  [[maybe_unused]] auto homo = [](long long _n, long long _r) {              \
    return _comb_inst.homo(_n, _r);                                          \
  };                                                                         \
  [[maybe_unused]] auto fact = [](long long _n) {                            \
    return _comb_inst.fact(_n);                                              \
  };                                                                         \
  [[maybe_unused]] auto ifact = [](auto _n) { return _comb_inst.ifact(_n); }

#define _COMB_INIT_1(T) _COMB_INIT_IMPL(T, 0)
#define _COMB_INIT_2(T, n) _COMB_INIT_IMPL(T, n)
#define _GET_COMB_INIT(_1, _2, NAME, ...) NAME
#define comb_init(...) \
  _GET_COMB_INIT(__VA_ARGS__, _COMB_INIT_2, _COMB_INIT_1, 0)(__VA_ARGS__)

#endif  // COMB_HPP
