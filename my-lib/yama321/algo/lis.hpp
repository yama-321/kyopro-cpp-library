#ifndef LIS_HPP
#define LIS_HPP

#include <algorithm>
#include <cstddef>
#include <vector>

/**
 * @brief 配列の最長増加部分列（LIS）を1つ復元して返す
 * @note  一般的な二分探索による実装で、時間 O(N log N)、空間 O(N) で動作する。
 *        LIS が複数ある場合はそのうちのいずれか1つを返す。
 *        空の場合は空の vector を返す。長さだけ欲しい場合は lis(a).size()
 * を使用する。 第2引数 strict を false
 * にすると広義単調増加（<=）になる（デフォルトは true で狭義 <）。
 *
 * ```cpp
 * std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
 * auto res = lis(a);  // {1, 4, 5, 9} や {1, 4, 5, 6}（長さ 4）
 *
 * // 広義単調増加（同じ値も許容）の場合
 * auto res_weak = lis(a, false);  // {1, 1, 5, 9} や {1, 1, 2, 6}（長さ 4）
 * ```
 */
template <typename Container>
std::vector<typename Container::value_type> lis(const Container& a,
                                                bool strict = true) {
  using T = typename Container::value_type;
  const std::size_t n = a.size();
  if (n == 0) return {};

  std::vector<T> vals;
  std::vector<T> dp;
  std::vector<std::size_t> dp_idx;
  std::vector<std::size_t> prev(n, n);
  vals.reserve(n);
  dp.reserve(n);
  dp_idx.reserve(n);

  std::size_t i = 0;
  for (const T& val : a) {
    vals.push_back(val);
    auto it = strict ? std::lower_bound(dp.begin(), dp.end(), val)
                     : std::upper_bound(dp.begin(), dp.end(), val);
    const auto pos = static_cast<std::size_t>(it - dp.begin());

    if (pos == dp.size()) {
      dp.push_back(val);
      dp_idx.push_back(i);
    } else {
      dp[pos] = val;
      dp_idx[pos] = i;
    }

    if (pos > 0) {
      prev[i] = dp_idx[pos - 1];
    }
    ++i;
  }

  std::vector<T> res;
  res.reserve(dp.size());
  for (std::size_t cur = dp_idx.back(); cur != n; cur = prev[cur]) {
    res.push_back(vals[cur]);
  }
  std::reverse(res.begin(), res.end());
  return res;
}

#endif  // LIS_HPP