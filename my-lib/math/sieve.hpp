#ifndef SIEVE_HPP
#define SIEVE_HPP

#include <vector>

/**
 * @brief エラトステネスの篩（素数の bool 表・素数列挙）
 *
 * Usage:
 *   auto is_p = sieve(N);          // is_p[x] := x が素数なら true
 *   auto primes = get_primes(N);   // N 以下の素数一覧 (vector<long long>)
 */

/// 0..n が素数かどうかの bool 表を返す O(N log log N)
inline std::vector<bool> sieve(long long n) {
  std::vector<bool> is_p(n + 1, true);
  if (n >= 0) is_p[0] = false;
  if (n >= 1) is_p[1] = false;
  for (long long i = 2; i <= n / i; ++i) {
    if (!is_p[i]) continue;
    for (long long j = i * i; j <= n; j += i) {
      is_p[j] = false;
    }
  }
  return is_p;
}

/// n 以下の素数一覧を返す O(N log log N)
inline std::vector<long long> get_primes(long long n) {
  auto is_p = sieve(n);
  std::vector<long long> res;
  for (long long i = 2; i <= n; ++i) {
    if (is_p[i]) res.push_back(i);
  }
  return res;
}

#endif  // SIEVE_HPP
