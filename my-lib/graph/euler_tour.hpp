#ifndef EULER_TOUR_HPP
#define EULER_TOUR_HPP

#include <vector>

/**
 * @brief 部分木クエリ専用のオイラーツアー（行きがけ順）
 * @note  頂点番号は 0-indexed ([0, n - 1])。
 *        頂点 v の部分木は半開区間 [in[v], out[v]) に対応し、
 *        tour[in[v] .. out[v] - 1] に部分木の全頂点が1回ずつ並ぶ。
 *
 * ```cpp
 * euler_tour g(n);
 * g.add_edge(0, 1);
 * g.add_edge(0, 2);
 * g.build();  // 根 0 で構築（別の根なら g.build(root)）
 * const auto& in = g.get_in();
 * const auto& out = g.get_out();
 * const auto& tour = g.get_tour();
 * ```
 */
class euler_tour {
 private:
  long long n = 0;
  std::vector<std::vector<long long>> graph;
  std::vector<long long> in;
  std::vector<long long> out;
  std::vector<long long> tour;

  void dfs(long long v, long long p) {
    in[v] = static_cast<long long>(tour.size());
    tour.push_back(v);
    for (long long to : graph[v]) {
      if (to == p) continue;
      dfs(to, v);
    }
    out[v] = static_cast<long long>(tour.size());
  }

 public:
  euler_tour() = default;

  /**
   * @brief 頂点数 n の空グラフを構築する
   * @note  頂点番号は 0-indexed ([0, n - 1])。
   *
   * ```cpp
   * euler_tour g(n);
   * ```
   */
  explicit euler_tour(long long n) : n(n), graph(n), in(n, -1), out(n, -1) {}

  /**
   * @brief 無向辺 (u <-> v) を追加する
   *
   * ```cpp
   * g.add_edge(u, v);
   * ```
   */
  void add_edge(long long u, long long v) {
    graph[u].push_back(v);
    graph[v].push_back(u);
  }

  /**
   * @brief 頂点 root を根としてオイラーツアーを構築する
   * @note  計算量 O(N)。根を変えて何度でも呼び出せる。
   *        頂点 v の部分木は半開区間 [in[v], out[v]) に対応する。
   *
   * ```cpp
   * g.build();      // 根 0 で構築
   * g.build(root);  // 根 root で構築
   * ```
   */
  void build(long long root = 0) {
    in.assign(n, -1);
    out.assign(n, -1);
    tour.clear();
    if (n == 0) return;
    tour.reserve(n);
    dfs(root, -1);
  }

  /**
   * @brief 各頂点の入時刻配列 in への定数参照を取得する
   * @note  頂点 v の部分木は半開区間 [in[v], out[v])、tour[in[v]] == v。
   *
   * ```cpp
   * const auto& in = g.get_in();
   * ```
   */
  const std::vector<long long>& get_in() const { return in; }

  /**
   * @brief 各頂点の出時刻配列 out への定数参照を取得する
   * @note  頂点 v の部分木は半開区間 [in[v], out[v])（半開区間の右端）。
   *
   * ```cpp
   * const auto& out = g.get_out();
   * ```
   */
  const std::vector<long long>& get_out() const { return out; }

  /**
   * @brief 行きがけ順の頂点列 tour への定数参照を取得する
   * @note  長さは root から到達可能な頂点数（木なら N）。
   *
   * ```cpp
   * const auto& tour = g.get_tour();
   * ```
   */
  const std::vector<long long>& get_tour() const { return tour; }
};

#endif  // EULER_TOUR_HPP
