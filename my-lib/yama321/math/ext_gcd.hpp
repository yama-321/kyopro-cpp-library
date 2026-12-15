#ifndef EXT_GCD_HPP
#define EXT_GCD_HPP

/**
 * @brief 拡張ユークリッドの互除法
 *
 * Usage:
 *   long long x, y;
 *   long long g = ext_gcd(a, b, x, y);  // ax + by = gcd(a, b) を満たす (x, y) を求め、gcd を返す
 */

/// ax + by = gcd(a, b) を満たす (x, y) を求め、gcd(a, b) を返す O(log min(a, b))
inline long long ext_gcd(long long a, long long b, long long& x, long long& y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }
  long long x1, y1;
  long long g = ext_gcd(b, a % b, x1, y1);
  x = y1;
  y = x1 - (a / b) * y1;
  return g;
}

#endif  // EXT_GCD_HPP