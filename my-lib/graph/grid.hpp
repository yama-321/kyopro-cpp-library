#ifndef GRID_HPP
#define GRID_HPP

#include <tuple>
#include <utility>

/**
 * @brief グリッド探索用の方向配列・範囲判定・多次元インデックス変換
 */
namespace grid {

constexpr long long dy[4] = {0, 1, 0, -1};
constexpr long long dx[4] = {1, 0, -1, 0};
constexpr long long dy8[8] = {0, 1, 1, 1, 0, -1, -1, -1};
constexpr long long dx8[8] = {1, 1, 0, -1, -1, -1, 0, 1};

template <class T>
bool grid_in(const T& g, long long y, long long x) {
  long long H = static_cast<long long>(g.size());
  long long W = H ? static_cast<long long>(g[0].size()) : 0;
  return 0 <= y && y < H && 0 <= x && x < W;
}

template <class T>
bool grid_out(const T& g, long long y, long long x) {
  return !grid_in(g, y, x);
}

/// 2次元 (y, x) <-> 1次元 [0, h * w)
struct ID2 {
  int h = 0, w = 0;
  ID2() = default;
  ID2(int h, int w) : h(h), w(w) {}
  int size() const { return h * w; }
  int enc(int y, int x) const { return y * w + x; }
  std::pair<int, int> dec(int v) const { return {v / w, v % w}; }
};

/// 3次元 (k, y, x) <-> 1次元 [0, s * h * w)
struct ID3 {
  int s = 0, h = 0, w = 0;
  ID3() = default;
  ID3(int s, int h, int w) : s(s), h(h), w(w) {}
  int size() const { return s * h * w; }
  int enc(int k, int y, int x) const { return (k * h + y) * w + x; }
  std::tuple<int, int, int> dec(int v) const {
    return {v / (h * w), (v / w) % h, v % w};
  }
};

/// 4次元 (a, b, y, x) <-> 1次元 [0, s * t * h * w)
struct ID4 {
  int s = 0, t = 0, h = 0, w = 0;
  ID4() = default;
  ID4(int s, int t, int h, int w) : s(s), t(t), h(h), w(w) {}
  int size() const { return s * t * h * w; }
  int enc(int a, int b, int y, int x) const {
    return ((a * t + b) * h + y) * w + x;
  }
  std::tuple<int, int, int, int> dec(int v) const {
    int x = v % w;
    v /= w;
    int y = v % h;
    v /= h;
    int b = v % t;
    v /= t;
    return {v, b, y, x};
  }
};

}  // namespace grid

using namespace grid;

#endif  // GRID_HPP