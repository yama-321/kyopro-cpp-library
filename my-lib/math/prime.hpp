#ifndef PRIME_HPP
#define PRIME_HPP

#include <algorithm>
#include <utility>
#include <vector>

/**
 * @brief 単発の整数論関数（素数判定・約数全列挙・素因数分解）
 *
 * Usage:
 *   bool ok = is_prime(n);          // 素数判定 O(sqrt(N))
 *   auto divs = divisors(n);        // 約数全列挙・昇順 O(sqrt(N))
 *   auto pf = factorize(n);         // 素因数分解 {素因数, 指数} O(sqrt(N))
 */

/// 素数判定 O(sqrt(N))
inline bool is_prime(long long n) {
  if (n < 2) return false;
  for (long long i = 2; i <= n / i; ++i) {
    if (n % i == 0) return false;
  }
  return true;
}

/// 約数全列挙（昇順ソート済み） O(sqrt(N))
inline std::vector<long long> divisors(long long n) {
  std::vector<long long> low, high;
  for (long long i = 1; i <= n / i; ++i) {
    if (n % i == 0) {
      low.push_back(i);
      if (i != n / i) high.push_back(n / i);
    }
  }
  std::reverse(high.begin(), high.end());
  low.insert(low.end(), high.begin(), high.end());
  return low;
}

/// 素因数分解（{素因数, 指数} の昇順リスト） O(sqrt(N))
inline std::vector<std::pair<long long, long long>> factorize(long long n) {
  std::vector<std::pair<long long, long long>> res;
  for (long long i = 2; i <= n / i; ++i) {
    if (n % i != 0) continue;
    long long cnt = 0;
    while (n % i == 0) {
      n /= i;
      ++cnt;
    }
    res.emplace_back(i, cnt);
  }
  if (n > 1) res.emplace_back(n, 1);
  return res;
}

#endif  // PRIME_HPP