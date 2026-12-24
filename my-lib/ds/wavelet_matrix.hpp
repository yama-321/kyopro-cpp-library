#ifndef WAVELET_MATRIX_HPP
#define WAVELET_MATRIX_HPP

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

/**
 * @brief 座標圧縮内蔵の静的 Wavelet Matrix
 * @note  負の数や 10^18 クラスを含む任意の順序付き型 T をそのまま扱える。
 *        区間はすべて半開区間 [l, r)（0-indexed）、k 番目クエリも 0-indexed。
 *        該当なしになり得るクエリ (prev_value / next_value) は std::optional<T>
 *        で返す。
 *
 * ```cpp
 * std::vector<long long> a = {5, -2, 1000000000000000000LL, 5, 1};
 * wavelet_matrix<long long> wm(a);
 * long long k0 = wm.kth_smallest(0, 5, 0);        // -2
 * long long cnt = wm.range_freq(0, 5, 0, 10);     // 3 ({5, 5, 1})
 * auto pv = wm.prev_value(0, 5, 5);               // std::optional<ll>(1)
 * auto nv = wm.next_value(0, 5, 6);               // std::optional<ll>(1e18)
 * ```
 */
template <typename T = long long>
class wavelet_matrix {
 private:
  struct BitVector {
    int n = 0;
    std::vector<std::uint64_t> bits;
    std::vector<int> sum;

    BitVector() = default;
    explicit BitVector(int n)
        : n(n), bits((n >> 6) + 1, 0), sum((n >> 6) + 1, 0) {}

    void set(int i) { bits[i >> 6] |= (std::uint64_t{1} << (i & 63)); }

    void build() {
      for (std::size_t i = 0; i + 1 < bits.size(); ++i) {
        sum[i + 1] = sum[i] + std::popcount(bits[i]);
      }
    }

    bool access(int i) const { return (bits[i >> 6] >> (i & 63)) & 1; }

    /// 半開区間 [0, r) に含まれる 1 の個数を返す
    int rank1(int r) const {
      std::uint64_t mask = (std::uint64_t{1} << (r & 63)) - 1;
      return sum[r >> 6] + std::popcount(bits[r >> 6] & mask);
    }

    /// 半開区間 [0, r) に含まれる 0 の個数を返す
    int rank0(int r) const { return r - rank1(r); }
  };

  int n = 0;
  int log = 0;
  std::vector<T> xs;
  std::vector<BitVector> bv;
  std::vector<int> mid;

  int range_freq_less_id(int l, int r, int upper_id) const {
    if (l >= r || upper_id <= 0) return 0;
    if (upper_id >= static_cast<int>(xs.size())) return r - l;
    int res = 0;
    for (int d = log - 1; d >= 0; --d) {
      int l1 = bv[d].rank1(l);
      int r1 = bv[d].rank1(r);
      int l0 = l - l1;
      int r0 = r - r1;
      if ((upper_id >> d) & 1) {
        res += r0 - l0;
        l = mid[d] + l1;
        r = mid[d] + r1;
      } else {
        l = l0;
        r = r0;
      }
    }
    return res;
  }

 public:
  wavelet_matrix() = default;

  /**
   * @brief 配列 a から Wavelet Matrix を構築する
   * @note  計算量 O(N log N)。空配列もそのまま構築可能。
   *
   * ```cpp
   * wavelet_matrix<long long> wm(a);
   * ```
   */
  explicit wavelet_matrix(const std::vector<T>& a)
      : n(static_cast<int>(a.size())), xs(a) {
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());

    const int m = static_cast<int>(xs.size());
    log = (m <= 1) ? 0
                   : static_cast<int>(
                         std::bit_width(static_cast<unsigned int>(m - 1)));
    if (log == 0) return;

    std::vector<int> cur(n), nxt(n);
    for (int i = 0; i < n; ++i) {
      cur[i] = static_cast<int>(
          std::lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin());
    }

    bv.assign(log, BitVector(n));
    mid.assign(log, 0);
    for (int d = log - 1; d >= 0; --d) {
      int zero_cnt = 0;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> d) & 1) {
          bv[d].set(i);
        } else {
          ++zero_cnt;
        }
      }
      bv[d].build();
      mid[d] = zero_cnt;

      int p0 = 0;
      int p1 = zero_cnt;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> d) & 1) {
          nxt[p1++] = cur[i];
        } else {
          nxt[p0++] = cur[i];
        }
      }
      cur.swap(nxt);
    }
  }

  /// 要素数を返す
  long long size() const { return n; }

  /// 空配列か判定する
  bool empty() const { return n == 0; }

  /**
   * @brief i 番目 (0-indexed) の要素を取得する
   * @note  計算量 O(log σ)。0 <= i < size() であること。
   *
   * ```cpp
   * long long v = wm.access(2);
   * ```
   */
  T access(long long i) const {
    assert(0 <= i && i < n);
    int idx = static_cast<int>(i);
    int id = 0;
    for (int d = log - 1; d >= 0; --d) {
      if (bv[d].access(idx)) {
        id |= (1 << d);
        idx = mid[d] + bv[d].rank1(idx);
      } else {
        idx = bv[d].rank0(idx);
      }
    }
    return xs[id];
  }

  /// i 番目 (0-indexed) の要素を取得する（access(i) と同じ）
  T operator[](long long i) const { return access(i); }

  /**
   * @brief 半開区間 [l, r) に含まれる値 x の個数を返す
   * @note  計算量 O(log σ)。l >= r（空区間）の場合は 0 を返す。
   *
   * ```cpp
   * long long cnt = wm.rank(1, 5, 42);
   * ```
   */
  long long rank(long long l, long long r, const T& x) const {
    assert(0 <= l && l <= n && 0 <= r && r <= n);
    if (l >= r) return 0;
    auto it = std::lower_bound(xs.begin(), xs.end(), x);
    if (it == xs.end() || *it != x) return 0;
    int li = static_cast<int>(l);
    int ri = static_cast<int>(r);
    int id = static_cast<int>(it - xs.begin());
    for (int d = log - 1; d >= 0; --d) {
      if ((id >> d) & 1) {
        li = mid[d] + bv[d].rank1(li);
        ri = mid[d] + bv[d].rank1(ri);
      } else {
        li = bv[d].rank0(li);
        ri = bv[d].rank0(ri);
      }
    }
    return ri - li;
  }

  /**
   * @brief 先頭区間 [0, r) に含まれる値 x の個数を返す
   * @note  計算量 O(log σ)。
   *
   * ```cpp
   * long long cnt = wm.rank(5, 42);
   * ```
   */
  long long rank(long long r, const T& x) const { return rank(0, r, x); }

  /**
   * @brief 半開区間 [l, r) で k 番目 (0-indexed) に小さい要素を返す
   * @note  計算量 O(log σ)。0 <= l < r <= size() かつ 0 <= k < r - l であること。
   *
   * ```cpp
   * long long mn = wm.kth_smallest(l, r, 0);
   * ```
   */
  T kth_smallest(long long l, long long r, long long k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    int li = static_cast<int>(l);
    int ri = static_cast<int>(r);
    int ki = static_cast<int>(k);
    int id = 0;
    for (int d = log - 1; d >= 0; --d) {
      int l1 = bv[d].rank1(li);
      int r1 = bv[d].rank1(ri);
      int l0 = li - l1;
      int r0 = ri - r1;
      int cnt0 = r0 - l0;
      if (ki < cnt0) {
        li = l0;
        ri = r0;
      } else {
        ki -= cnt0;
        id |= (1 << d);
        li = mid[d] + l1;
        ri = mid[d] + r1;
      }
    }
    return xs[id];
  }

  /**
   * @brief 半開区間 [l, r) で k 番目 (0-indexed) に大きい要素を返す
   * @note  計算量 O(log σ)。0 <= l < r <= size() かつ 0 <= k < r - l であること。
   *
   * ```cpp
   * long long mx = wm.kth_largest(l, r, 0);
   * ```
   */
  T kth_largest(long long l, long long r, long long k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    return kth_smallest(l, r, (r - l) - 1 - k);
  }

  /**
   * @brief 半開区間 [l, r) に含まれる upper 未満 (< upper) の要素数を返す
   * @note  計算量 O(log σ)。l >= r（空区間）の場合は 0 を返す。
   *
   * ```cpp
   * long long cnt = wm.range_freq(l, r, 100);  // [l, r) で 100 未満の個数
   * ```
   */
  long long range_freq(long long l, long long r, const T& upper) const {
    assert(0 <= l && l <= n && 0 <= r && r <= n);
    if (l >= r) return 0;
    int upper_id = static_cast<int>(
        std::lower_bound(xs.begin(), xs.end(), upper) - xs.begin());
    return range_freq_less_id(static_cast<int>(l), static_cast<int>(r),
                              upper_id);
  }

  /**
   * @brief 半開区間 [l, r) に含まれる [lower, upper) の要素数を返す
   * @note  計算量 O(log σ)。l >= r または lower >= upper の場合は 0 を返す。
   *
   * ```cpp
   * long long cnt = wm.range_freq(l, r, 10, 50);  // [l, r) で 10 <= x < 50 の個数
   * ```
   */
  long long range_freq(long long l, long long r, const T& lower,
                       const T& upper) const {
    assert(0 <= l && l <= n && 0 <= r && r <= n);
    if (l >= r || !(lower < upper)) return 0;
    return range_freq(l, r, upper) - range_freq(l, r, lower);
  }

  /**
   * @brief 半開区間 [l, r) に含まれる upper 未満 (< upper) の最大値を返す
   * @note  計算量 O(log σ)。該当する要素がない場合は std::nullopt を返す。
   *
   * ```cpp
   * if (auto v = wm.prev_value(l, r, x)) {
   *   // *v は [l, r) 内で x 未満の最大値
   * }
   * ```
   */
  std::optional<T> prev_value(long long l, long long r, const T& upper) const {
    assert(0 <= l && l <= n && 0 <= r && r <= n);
    if (l >= r) return std::nullopt;
    long long cnt = range_freq(l, r, upper);
    if (cnt == 0) return std::nullopt;
    return kth_smallest(l, r, cnt - 1);
  }

  /**
   * @brief 半開区間 [l, r) に含まれる lower 以上 (>= lower) の最小値を返す
   * @note  計算量 O(log σ)。該当する要素がない場合は std::nullopt を返す。
   *
   * ```cpp
   * if (auto v = wm.next_value(l, r, x)) {
   *   // *v は [l, r) 内で x 以上の最小値
   * }
   * ```
   */
  std::optional<T> next_value(long long l, long long r, const T& lower) const {
    assert(0 <= l && l <= n && 0 <= r && r <= n);
    if (l >= r) return std::nullopt;
    long long cnt = range_freq(l, r, lower);
    if (cnt == r - l) return std::nullopt;
    return kth_smallest(l, r, cnt);
  }
};

#endif  // WAVELET_MATRIX_HPP
