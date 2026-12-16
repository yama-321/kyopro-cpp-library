#ifndef MY_LIB_DEBUG_HPP
#define MY_LIB_DEBUG_HPP

#include <bits/stdc++.h>

#ifdef _GLIBCXX_DEBUG
template <class T, class U>
std::ostream& operator<<(std::ostream& os, const std::pair<T, U>& p);
template <class... Args>
std::ostream& operator<<(std::ostream& os, const std::tuple<Args...>& t);
template <class T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v);
template <class T>
std::ostream& operator<<(std::ostream& os, const std::set<T>& s);
template <class K, class V>
std::ostream& operator<<(std::ostream& os, const std::map<K, V>& m);

template <class T, class U>
std::ostream& operator<<(std::ostream& os, const std::pair<T, U>& p) {
  return os << "(" << p.first << ", " << p.second << ")";
}
template <class... Args>
std::ostream& operator<<(std::ostream& os, const std::tuple<Args...>& t) {
  os << "(";
  if constexpr (sizeof...(Args) > 0) {
    std::apply(
        [&](const auto&... args) {
          size_t i = 0;
          ((os << (i++ ? ", " : "") << args), ...);
        },
        t);
  }
  return os << ")";
}
template <class T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v) {
  os << "[";
  for (size_t i = 0; i < v.size(); ++i) os << (i ? " " : "") << v[i];
  return os << "]";
}
template <class T>
std::ostream& operator<<(std::ostream& os, const std::set<T>& s) {
  os << "{";
  bool f = 1;
  for (auto& x : s) os << (f ? "" : " ") << x, f = 0;
  return os << "}";
}
template <class K, class V>
std::ostream& operator<<(std::ostream& os, const std::map<K, V>& m) {
  os << "{";
  bool f = 1;
  for (auto& [k, v] : m) os << (f ? "" : " ") << k << ": " << v, f = 0;
  return os << "}";
}
// clang-format off
#define debug(...) std::cerr << "[" << #__VA_ARGS__ << "]:", [](auto... a) { std::cerr << std::boolalpha; ((std::cerr << " " << a), ...); std::cerr << "\n"; }(__VA_ARGS__)
// clang-format on
#else
#undef debug
#define debug(...) ((void)0)
#endif

#endif  // MY_LIB_DEBUG_HPP