#ifndef RLE_HPP
#define RLE_HPP

#include <utility>
#include <vector>

/**
 * @brief 配列や文字列をランレングス圧縮し、{値, 個数} の配列を返す
 * @note  戻り値は {値, 個数}（std::pair<T, long long>）の vector。
 *        空の場合は空の vector を返す。
 *        文字列リテラル（"aaabb"）を直接渡す場合は std::string("aaabb")
 * にすること。
 *
 * ```cpp
 * std::vector<int> a = {1, 1, 2, 2, 2, 1};
 * auto rle = rle_build(a);  // {{1, 2}, {2, 3}, {1, 1}}
 * for (auto [val, cnt] : rle) { ... }
 *
 * std::string s = "aaabbc";
 * auto rle_s = rle_build(s);  // {{'a', 3}, {'b', 2}, {'c', 1}}
 * ```
 */
template <typename Container>
std::vector<std::pair<typename Container::value_type, long long>> rle_build(
    const Container& a) {
  using T = typename Container::value_type;
  std::vector<std::pair<T, long long>> res;
  for (const T& x : a) {
    if (!res.empty() && res.back().first == x) {
      ++res.back().second;
    } else {
      res.emplace_back(x, 1LL);
    }
  }
  return res;
}

#endif  // RLE_HPP