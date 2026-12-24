#ifndef BASE_HPP
#define BASE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

/**
 * @brief 文字列の進数変換（2〜36進数対応・任意桁数）
 *
 * Usage:
 *   std::string s = base_convert("255", 10, 16);  // "FF"
 *   std::string b = base_convert("ff", 16, 2);    // "11111111"
 */

/// from_base 進数の文字列 s を to_base 進数の文字列に変換する O(|S|^2)
inline std::string base_convert(const std::string& s, long long from_base,
                                long long to_base) {
  assert(2 <= from_base && from_base <= 36);
  assert(2 <= to_base && to_base <= 36);
  if (s.empty()) return "0";

  bool neg = (s[0] == '-');
  std::vector<int> digits;
  digits.reserve(s.size());
  for (std::size_t i = neg ? 1 : 0; i < s.size(); ++i) {
    char c = s[i];
    int d = 0;
    if ('0' <= c && c <= '9') {
      d = c - '0';
    } else if ('A' <= c && c <= 'Z') {
      d = c - 'A' + 10;
    } else if ('a' <= c && c <= 'z') {
      d = c - 'a' + 10;
    } else {
      assert(false);
    }
    assert(d < from_base);
    digits.push_back(d);
  }

  std::string res;
  while (!digits.empty()) {
    std::vector<int> next;
    long long rem = 0;
    for (int d : digits) {
      long long cur = rem * from_base + d;
      int q = static_cast<int>(cur / to_base);
      rem = cur % to_base;
      if (!next.empty() || q != 0) next.push_back(q);
    }
    res.push_back(rem < 10 ? static_cast<char>('0' + rem)
                           : static_cast<char>('A' + rem - 10));
    digits = std::move(next);
  }

  if (res.empty()) return "0";
  if (neg && res != "0") res.push_back('-');
  std::reverse(res.begin(), res.end());
  return res;
}

#endif  // BASE_HPP