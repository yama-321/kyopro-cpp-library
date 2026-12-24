#ifndef DIJKSTRA_HPP
#define DIJKSTRA_HPP

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

/**
 * @brief 非負重みグラフに対するダイクストラ法（単一・多始点最短経路）
 * @note  頂点番号は 0-indexed ([0, n - 1])。辺は {to, cost} の順で保持する。
 *
 * ```cpp
 * dijkstra<long long> g(n);
 * g.add_edge(0, 1, 5);
 * g.build(0);
 * long long d = g.dist(n - 1);
 * ```
 */
template <typename T = long long>
class dijkstra {
 public:
  /**
   * @brief 辺の表現 {to, cost}
   */
  struct Edge {
    long long to;  ///< 行き先頂点
    T cost;        ///< 辺の重み（非負）
  };

  static constexpr T INF = std::numeric_limits<T>::max() / 4;

 private:
  long long n = 0;
  std::vector<std::vector<Edge>>
      graph;  // graph[v] := 頂点 v から出る {to, cost} のリスト
  std::vector<T> d;
  std::vector<long long> prev;

  template <typename PQ>
  void run(PQ& pq) {
    while (!pq.empty()) {
      auto [cur_d, v] = pq.top();
      pq.pop();
      if (d[v] < cur_d) continue;

      for (const auto& [to, cost] : graph[v]) {
        T nd = cur_d + cost;
        if (d[to] > nd) {
          d[to] = nd;
          prev[to] = v;
          pq.push({nd, to});
        }
      }
    }
  }

 public:
  dijkstra() = default;

  /**
   * @brief 頂点数 n の空グラフを構築する
   * @note  頂点番号は 0-indexed ([0, n - 1])。
   *
   * ```cpp
   * dijkstra<long long> g(n);
   * ```
   */
  explicit dijkstra(long long n) : n(n), graph(n), d(n, INF), prev(n, -1) {}

  /**
   * @brief 有向辺 (from -> to, cost) を追加する
   * @note  辺の重み cost は非負であること。内部では Edge{to, cost} として格納。
   *
   * ```cpp
   * g.add_edge(u, v, cost);
   * ```
   */
  void add_edge(long long from, long long to, T cost) {
    graph[from].push_back(Edge{to, cost});
  }

  /**
   * @brief 無向辺 (u <-> v, cost) を追加する
   * @note  辺の重み cost は非負であること。
   *
   * ```cpp
   * g.add_undirected_edge(u, v, cost);
   * ```
   */
  void add_undirected_edge(long long u, long long v, T cost) {
    graph[u].push_back(Edge{v, cost});
    graph[v].push_back(Edge{u, cost});
  }

  /**
   * @brief 単一始点から全頂点への最短距離を計算する
   * @note  計算量 O((V + E) log V)。
   *        頂点重みがある場合は init_cost に始点の重みを渡す。
   *        始点を変えて何度でも呼び出せる。
   *
   * ```cpp
   * g.build(0);           // 始点 0、初期コスト 0
   * g.build(0, a[0]);     // 始点 0、初期コスト a[0]
   * ```
   */
  void build(long long start, T init_cost = 0) {
    d.assign(n, INF);
    prev.assign(n, -1);

    using P = std::pair<T, long long>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    d[start] = init_cost;
    pq.push({init_cost, start});
    run(pq);
  }

  /**
   * @brief 複数始点から全頂点への最短距離を計算する
   * @note  計算量 O((V + E) log V)。すべての始点の初期コストは 0 となる。
   *
   * ```cpp
   * g.build({0, 3, 5});  // 頂点 0, 3, 5 をすべて距離 0 の始点とする
   * ```
   */
  void build(const std::vector<long long>& starts) {
    d.assign(n, INF);
    prev.assign(n, -1);

    using P = std::pair<T, long long>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    for (long long s : starts) {
      d[s] = 0;
      pq.push({0, s});
    }
    run(pq);
  }

  /**
   * @brief 頂点 v までの最短距離を取得する
   * @note  到達不可の場合は INF を返す。build() の実行後に呼ぶこと。
   *
   * ```cpp
   * long long ans = g.dist(goal);
   * if (ans == dijkstra<long long>::INF) ans = -1;
   * ```
   */
  T dist(long long v) const { return d[v]; }

  /**
   * @brief 全頂点の最短距離配列への定数参照を取得する
   * @note  到達不可の頂点には INF が入っている。
   *
   * ```cpp
   * const auto& dists = g.dists();
   * ```
   */
  const std::vector<T>& dists() const { return d; }

  /**
   * @brief 頂点 v が始点から到達可能か判定する
   *
   * ```cpp
   * if (g.reachable(goal)) {
   *   long long ans = g.dist(goal);
   * }
   * ```
   */
  bool reachable(long long v) const { return d[v] != INF; }

  /**
   * @brief 始点から goal までの最短経路（頂点列）を復元する
   * @note  到達不可の場合は空の vector を返す。
   *        最短経路が複数ある場合はそのうちの1つを返す。
   *
   * ```cpp
   * auto path = g.get_path(goal);
   * for (long long v : path) {
   *   // 始点から goal までの頂点が順に得られる
   * }
   * ```
   */
  std::vector<long long> get_path(long long goal) const {
    if (!reachable(goal)) return {};
    std::vector<long long> path;
    for (long long cur = goal; cur != -1; cur = prev[cur]) {
      path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    return path;
  }

  /**
   * @brief 内部の隣接リストへの定数参照を取得する（巡回・デバッグ用）
   * @note  各辺は Edge{to, cost} で格納されている。
   *
   * ```cpp
   * for (const auto& [to, cost] : g.get_graph()[v]) {
   *   // v -> to の辺（重み cost）
   * }
   * ```
   */
  const std::vector<std::vector<Edge>>& get_graph() const { return graph; }
};

#endif  // DIJKSTRA_HPP
