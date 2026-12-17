#ifndef LCS_BITSET_HPP
#define LCS_BITSET_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace lcs_bitset_detail {

inline std::vector<int> lcs_row(std::string_view s, std::string_view t,
                                bool rev, std::vector<std::uint64_t>& mask_buf,
                                std::vector<std::uint64_t>& dp_buf,
                                std::vector<unsigned char>& used_chars,
                                std::vector<unsigned char>& seen) {
  const std::size_t n = s.size();
  const std::size_t m = t.size();
  std::vector<int> row(m + 1, 0);
  if (n == 0 || m == 0) return row;

  const std::size_t w = (m + 63) / 64;
  if (mask_buf.size() < 256 * w) mask_buf.assign(256 * w, 0);
  if (dp_buf.size() < w) dp_buf.resize(w);
  std::fill(dp_buf.begin(), dp_buf.begin() + w, 0);

  used_chars.clear();
  for (std::size_t j = 0; j < m; ++j) {
    const auto c = static_cast<unsigned char>(rev ? t[m - 1 - j] : t[j]);
    if (!seen[c]) {
      seen[c] = 1;
      used_chars.push_back(c);
    }
    mask_buf[static_cast<std::size_t>(c) * w + (j >> 6)] |= (1ULL << (j & 63));
  }

  for (std::size_t i = 0; i < n; ++i) {
    const auto c = static_cast<unsigned char>(rev ? s[n - 1 - i] : s[i]);
    const std::uint64_t* mc = &mask_buf[static_cast<std::size_t>(c) * w];
    std::uint64_t carry = 1;
    std::uint64_t borrow = 0;

    for (std::size_t k = 0; k < w; ++k) {
      const std::uint64_t x = dp_buf[k] | mc[k];
      const std::uint64_t y = (dp_buf[k] << 1) | carry;
      carry = dp_buf[k] >> 63;

      const std::uint64_t diff = x - y - borrow;
      borrow = borrow ? (x <= y) : (x < y);

      dp_buf[k] = x & ~diff;
    }
  }

  int acc = 0;
  for (std::size_t j = 0; j < m; ++j) {
    acc += static_cast<int>((dp_buf[j >> 6] >> (j & 63)) & 1ULL);
    row[j + 1] = acc;
  }

  for (unsigned char c : used_chars) {
    std::fill_n(&mask_buf[static_cast<std::size_t>(c) * w], w, 0);
    seen[c] = 0;
  }

  return row;
}

inline void hirschberg(std::string_view s, std::string_view t, std::string& out,
                       std::vector<std::uint64_t>& mask_buf,
                       std::vector<std::uint64_t>& dp_buf,
                       std::vector<unsigned char>& used_chars,
                       std::vector<unsigned char>& seen) {
  const std::size_t n = s.size();
  const std::size_t m = t.size();
  if (n == 0 || m == 0) return;

  if (n == 1) {
    if (t.find(s[0]) != std::string_view::npos) {
      out.push_back(s[0]);
    }
    return;
  }
  if (m == 1) {
    if (s.find(t[0]) != std::string_view::npos) {
      out.push_back(t[0]);
    }
    return;
  }

  const std::size_t mid = n / 2;
  const std::string_view s1 = s.substr(0, mid);
  const std::string_view s2 = s.substr(mid);

  const std::vector<int> left =
      lcs_row(s1, t, false, mask_buf, dp_buf, used_chars, seen);
  const std::vector<int> right =
      lcs_row(s2, t, true, mask_buf, dp_buf, used_chars, seen);

  std::size_t best_j = 0;
  int best_len = -1;
  for (std::size_t j = 0; j <= m; ++j) {
    const int len = left[j] + right[m - j];
    if (len > best_len) {
      best_len = len;
      best_j = j;
    }
  }

  hirschberg(s1, t.substr(0, best_j), out, mask_buf, dp_buf, used_chars, seen);
  hirschberg(s2, t.substr(best_j), out, mask_buf, dp_buf, used_chars, seen);
}

}  // namespace lcs_bitset_detail

/**
 * @brief 2つの文字列の最長共通部分列（LCS）を1つ復元して返す
 * @note  bitset 高速化 + Hirschberg 法により、時間 O(|s||t| / 64)、空間
 * O(min(|s|, |t|)) で動作する。 LCS
 * が複数ある場合はそのうちのいずれか1つを返す。
 *        共通する文字がない場合や空文字列が渡された場合は空文字列 "" を返す。
 *        引数は std::string_view のため、std::string
 * や文字列リテラルをそのまま渡せる。
 *
 * ```cpp
 * std::string s = "abcbdab";
 * std::string t = "bdcaba";
 * std::string res = lcs_bitset(s, t);  // 例: "bcba"（長さ 4）
 *
 * std::string res2 = lcs_bitset("axyb", "abyxb");  // "ayb" または "axb"
 * ```
 */
inline std::string lcs_bitset(std::string_view s, std::string_view t) {
  if (s.empty() || t.empty()) return {};
  if (s.size() < t.size()) std::swap(s, t);

  const std::size_t w = (t.size() + 63) / 64;
  std::vector<std::uint64_t> mask_buf(256 * w, 0);
  std::vector<std::uint64_t> dp_buf(w, 0);
  std::vector<unsigned char> used_chars;
  used_chars.reserve(256);
  std::vector<unsigned char> seen(256, 0);

  std::string result;
  lcs_bitset_detail::hirschberg(s, t, result, mask_buf, dp_buf, used_chars,
                                seen);
  return result;
}

#endif  // LCS_BITSET_HPP