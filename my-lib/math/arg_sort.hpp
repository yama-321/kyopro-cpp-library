#ifndef ARG_SORT_HPP
#define ARG_SORT_HPP

#include <algorithm>
#include <utility>
#include <vector>

/**
 * @brief 整数座標の偏角ソート・偏角比較（反時計回り [0, 2π) / 誤差なし）
 *
 * Usage:
 *   sort_by_arg(pts);                                       // 偏角順（同偏角は距離昇順、原点は最後）
 *   auto l = std::lower_bound(pts.begin(), pts.end(), p, arg_less); // 同偏角区間の検索
 *   if (is_same_arg(a, b)) ...                              // 同偏角判定
 */

/// 外積 (a × b)
inline __int128 cross(const std::pair<long long, long long>& a,
                      const std::pair<long long, long long>& b) {
  return static_cast<__int128>(a.first) * b.second -
         static_cast<__int128>(a.second) * b.first;
}

/// 上半平面（+x軸含む、原点除く）にあるか判定
inline bool is_upper(long long x, long long y) {
  return y > 0 || (y == 0 && x > 0);
}

/// 偏角比較関数（+x軸から反時計回り [0, 2π)、原点は最後、同偏角は距離昇順）
inline bool cmp_arg(const std::pair<long long, long long>& a,
                    const std::pair<long long, long long>& b) {
  auto [ax, ay] = a;
  auto [bx, by] = b;
  bool a0 = (ax == 0 && ay == 0);
  bool b0 = (bx == 0 && by == 0);
  if (a0 || b0) return a0 < b0;

  bool ha = is_upper(ax, ay);
  bool hb = is_upper(bx, by);
  if (ha != hb) return ha > hb;

  __int128 cr = cross(a, b);
  if (cr != 0) return cr > 0;

  return static_cast<__int128>(ax) * ax + static_cast<__int128>(ay) * ay <
         static_cast<__int128>(bx) * bx + static_cast<__int128>(by) * by;
}

/// 配列を偏角順にソートする O(N log N)
inline void sort_by_arg(std::vector<std::pair<long long, long long>>& pts) {
  std::sort(pts.begin(), pts.end(), cmp_arg);
}

/// 偏角だけの比較関数（同偏角なら同値、std::lower_bound 等で使用）
inline bool arg_less(const std::pair<long long, long long>& a,
                     const std::pair<long long, long long>& b) {
  if (a == std::pair<long long, long long>{0, 0}) return false;
  if (b == std::pair<long long, long long>{0, 0}) return true;

  bool ha = is_upper(a.first, a.second);
  bool hb = is_upper(b.first, b.second);
  if (ha != hb) return ha > hb;

  return cross(a, b) > 0;
}

/// 2つの点が同偏角か判定する
inline bool is_same_arg(const std::pair<long long, long long>& a,
                        const std::pair<long long, long long>& b) {
  return !arg_less(a, b) && !arg_less(b, a);
}

#endif  // ARG_SORT_HPP