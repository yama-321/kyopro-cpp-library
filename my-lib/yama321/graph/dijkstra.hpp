#ifndef DIJKSTRA_HPP
#define DIJKSTRA_HPP

#include <algorithm>
#include <functional>
#include <limits>
#include <map>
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
    int to;  ///< 行き先頂点
    T cost;  ///< 辺の重み（非負）
  };

  static constexpr T INF = std::numeric_limits<T>::max() / 4;

 private:
  int n = 0;
  std::vector<std::vector<Edge>>
      graph;  // graph[v] := 頂点 v から出る {to, cost} のリスト
  std::vector<T> d;
  std::vector<int> prev;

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
  explicit dijkstra(int n) : n(n), graph(n), d(n, INF), prev(n, -1) {}

  /**
   * @brief 有向辺 (from -> to, cost) を追加する
   * @note  辺の重み cost は非負であること。内部では Edge{to, cost} として格納。
   *
   * ```cpp
   * g.add_edge(u, v, cost);
   * ```
   */
  void add_edge(int from, int to, T cost) {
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
  void add_undirected_edge(int u, int v, T cost) {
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
  void build(int start, T init_cost = 0) {
    d.assign(n, INF);
    prev.assign(n, -1);

    using P = std::pair<T, int>;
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
  void build(const std::vector<int>& starts) {
    d.assign(n, INF);
    prev.assign(n, -1);

    using P = std::pair<T, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    for (int s : starts) {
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
  T dist(int v) const { return d[v]; }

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
  bool reachable(int v) const { return d[v] != INF; }

  /**
   * @brief 始点から goal までの最短経路（頂点列）を復元する
   * @note  到達不可の場合は空の vector を返す。
   *        最短経路が複数ある場合はそのうちの1つを返す。
   *
   * ```cpp
   * auto path = g.get_path(goal);
   * for (int v : path) {
   *   // 始点から goal までの頂点が順に得られる
   * }
   * ```
   */
  std::vector<int> get_path(int goal) const {
    if (!reachable(goal)) return {};
    std::vector<int> path;
    for (int cur = goal; cur != -1; cur = prev[cur]) {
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

/**
 * @brief 頂点番号が疎・巨大な非負重みグラフに対するダイクストラ法（std::map
 * 版）
 * @note  辺は {to, cost} の順で保持する。
 *        頂点型 V は比較可能（operator< あり）であれば long long や pair
 * 等も使用可能。
 *
 * ```cpp
 * std::map<long long, std::pair<long long, long long>> mp;
 * mp[1] = {1000000000LL, 5};
 *
 * sparse_dijkstra<> g(mp);
 * g.build(1);
 * long long d = g.dist(1000000000LL);
 * ```
 */
template <typename V = long long, typename T = long long>
class sparse_dijkstra {
 public:
  /**
   * @brief 辺の表現 {to, cost}
   */
  struct Edge {
    V to;    ///< 行き先頂点
    T cost;  ///< 辺の重み（非負）
  };

  static constexpr T INF = std::numeric_limits<T>::max() / 4;

 private:
  std::map<V, std::vector<Edge>>
      graph;  // graph[v] := 頂点 v から出る {to, cost} のリスト
  std::map<V, T> d;
  std::map<V, V> prev;

  template <typename PQ>
  void run(PQ& pq) {
    while (!pq.empty()) {
      auto [cur_d, v] = pq.top();
      pq.pop();
      if (d[v] < cur_d) continue;

      auto it_g = graph.find(v);
      if (it_g == graph.end()) continue;

      for (const auto& [to, cost] : it_g->second) {
        T nd = cur_d + cost;
        auto it_to = d.find(to);
        if (it_to == d.end() || it_to->second > nd) {
          d[to] = nd;
          prev[to] = v;
          pq.push({nd, to});
        }
      }
    }
  }

 public:
  sparse_dijkstra() = default;

  /**
   * @brief map<V, pair<V, T>> から構築する（各頂点から出る辺が1本、{to, cost}）
   * @note  辺の重み cost は非負であること。
   *
   * ```cpp
   * std::map<long long, std::pair<long long, long long>> mp;
   * mp[u] = {v, cost};
   * sparse_dijkstra<> g(mp);
   * ```
   */
  explicit sparse_dijkstra(const std::map<V, std::pair<V, T>>& mp) {
    for (const auto& [from, edge] : mp) {
      graph[from].push_back(Edge{edge.first, edge.second});
    }
  }

  /**
   * @brief map<V, vector<pair<V, T>>>
   * から構築する（各頂点から出る辺が複数、{to, cost}）
   * @note  辺の重み cost は非負であること。
   *
   * ```cpp
   * std::map<long long, std::vector<std::pair<long long, long long>>> mp;
   * mp[u].push_back({v, cost});
   * sparse_dijkstra<> g(mp);
   * ```
   */
  explicit sparse_dijkstra(
      const std::map<V, std::vector<std::pair<V, T>>>& mp) {
    for (const auto& [from, edges] : mp) {
      auto& vec = graph[from];
      vec.reserve(edges.size());
      for (const auto& [to, cost] : edges) {
        vec.push_back(Edge{to, cost});
      }
    }
  }

  /**
   * @brief 有向辺 (from -> to, cost) を追加する
   * @note  辺の重み cost は非負であること。内部では Edge{to, cost} として格納。
   *
   * ```cpp
   * g.add_edge(u, v, cost);
   * ```
   */
  void add_edge(const V& from, const V& to, T cost) {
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
  void add_undirected_edge(const V& u, const V& v, T cost) {
    graph[u].push_back(Edge{v, cost});
    graph[v].push_back(Edge{u, cost});
  }

  /**
   * @brief 単一始点から到達可能な全頂点への最短距離を計算する
   * @note  計算量 O((V + E) log V)。
   *        頂点重みがある場合は init_cost に始点の重みを渡す。
   *        始点を変えて何度でも呼び出せる。
   *
   * ```cpp
   * g.build(start);
   * g.build(start, init_cost);
   * ```
   */
  void build(const V& start, T init_cost = 0) {
    d.clear();
    prev.clear();

    using P = std::pair<T, V>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    d[start] = init_cost;
    pq.push({init_cost, start});
    run(pq);
  }

  /**
   * @brief 複数始点から到達可能な全頂点への最短距離を計算する
   * @note  計算量 O((V + E) log V)。すべての始点の初期コストは 0 となる。
   *
   * ```cpp
   * g.build({1LL, 100LL, 1000000000LL});
   * ```
   */
  void build(const std::vector<V>& starts) {
    d.clear();
    prev.clear();

    using P = std::pair<T, V>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    for (const V& s : starts) {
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
   * ```
   */
  T dist(const V& v) const {
    auto it = d.find(v);
    return (it != d.end()) ? it->second : INF;
  }

  /**
   * @brief 到達可能な全頂点の最短距離マップへの定数参照を取得する
   * @note  到達不可の頂点はマップに含まれない。
   *
   * ```cpp
   * for (const auto& [v, dist_v] : g.dists()) { ... }
   * ```
   */
  const std::map<V, T>& dists() const { return d; }

  /**
   * @brief 頂点 v が始点から到達可能か判定する
   *
   * ```cpp
   * if (g.reachable(goal)) {
   *   long long ans = g.dist(goal);
   * }
   * ```
   */
  bool reachable(const V& v) const { return d.find(v) != d.end(); }

  /**
   * @brief 始点から goal までの最短経路（頂点列）を復元する
   * @note  到達不可の場合は空の vector を返す。
   *        最短経路が複数ある場合はそのうちの1つを返す。
   *
   * ```cpp
   * auto path = g.get_path(goal);
   * ```
   */
  std::vector<V> get_path(const V& goal) const {
    if (!reachable(goal)) return {};
    std::vector<V> path;
    V cur = goal;
    while (true) {
      path.push_back(cur);
      auto it = prev.find(cur);
      if (it == prev.end()) break;
      cur = it->second;
    }
    std::reverse(path.begin(), path.end());
    return path;
  }

  /**
   * @brief 内部の隣接リストマップへの定数参照を取得する（巡回・デバッグ用）
   * @note  各辺は Edge{to, cost} で格納されている。
   *
   * ```cpp
   * for (const auto& [from, edges] : g.get_graph()) {
   *   for (const auto& [to, cost] : edges) { ... }
   * }
   * ```
   */
  const std::map<V, std::vector<Edge>>& get_graph() const { return graph; }
};

#endif  // DIJKSTRA_HPP