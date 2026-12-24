#ifndef BFS_HPP
#define BFS_HPP

#include <algorithm>
#include <queue>
#include <vector>

/**
 * @brief 重みなしグラフに対する幅優先探索（単一・多始点最短経路）
 * @note  頂点番号は 0-indexed ([0, n - 1])。到達不可の距離は -1。
 *
 * ```cpp
 * bfs g(n);
 * g.add_undirected_edge(0, 1);
 * g.build(0);
 * long long d = g.dist(n - 1);
 * ```
 */
class bfs {
 private:
  long long n = 0;
  std::vector<std::vector<long long>> graph;
  std::vector<long long> d;
  std::vector<long long> prev;

  void run(std::queue<long long>& que) {
    while (!que.empty()) {
      long long v = que.front();
      que.pop();
      for (long long to : graph[v]) {
        if (d[to] != -1) continue;
        d[to] = d[v] + 1;
        prev[to] = v;
        que.push(to);
      }
    }
  }

 public:
  bfs() = default;

  /**
   * @brief 頂点数 n の空グラフを構築する
   * @note  頂点番号は 0-indexed ([0, n - 1])。
   *
   * ```cpp
   * bfs g(n);
   * ```
   */
  explicit bfs(long long n) : n(n), graph(n), d(n, -1), prev(n, -1) {}

  /**
   * @brief 有向辺 (from -> to) を追加する
   *
   * ```cpp
   * g.add_edge(u, v);
   * ```
   */
  void add_edge(long long from, long long to) { graph[from].push_back(to); }

  /**
   * @brief 無向辺 (u <-> v) を追加する
   *
   * ```cpp
   * g.add_undirected_edge(u, v);
   * ```
   */
  void add_undirected_edge(long long u, long long v) {
    graph[u].push_back(v);
    graph[v].push_back(u);
  }

  /**
   * @brief 単一始点から全頂点への最短距離を計算する
   * @note  計算量 O(V + E)。始点を変えて何度でも呼び出せる。
   *
   * ```cpp
   * g.build(0);
   * ```
   */
  void build(long long start) {
    d.assign(n, -1);
    prev.assign(n, -1);

    std::queue<long long> que;
    d[start] = 0;
    que.push(start);
    run(que);
  }

  /**
   * @brief 複数始点から全頂点への最短距離を計算する
   * @note  計算量 O(V + E)。すべての始点の距離は 0 となる。
   *        始点を変えて何度でも呼び出せる。
   *
   * ```cpp
   * g.build({0, 3, 5});  // 頂点 0, 3, 5 をすべて距離 0 の始点とする
   * ```
   */
  void build(const std::vector<long long>& starts) {
    d.assign(n, -1);
    prev.assign(n, -1);

    std::queue<long long> que;
    for (long long s : starts) {
      if (d[s] != -1) continue;
      d[s] = 0;
      que.push(s);
    }
    run(que);
  }

  /**
   * @brief 頂点 v までの最短距離を取得する
   * @note  到達不可の場合は -1 を返す。build() の実行後に呼ぶこと。
   *
   * ```cpp
   * long long ans = g.dist(goal);
   * ```
   */
  long long dist(long long v) const { return d[v]; }

  /**
   * @brief 全頂点の最短距離配列への定数参照を取得する
   * @note  到達不可の頂点には -1 が入っている。
   *
   * ```cpp
   * const auto& dists = g.dists();
   * ```
   */
  const std::vector<long long>& dists() const { return d; }

  /**
   * @brief 頂点 v が始点から到達可能か判定する
   *
   * ```cpp
   * if (g.reachable(goal)) {
   *   long long ans = g.dist(goal);
   * }
   * ```
   */
  bool reachable(long long v) const { return d[v] != -1; }

  /**
   * @brief 始点から goal までの最短経路（頂点列）を復元する
   * @note  到達不可の場合は空の vector を返す。
   *        最短経路が複数ある場合はそのうちの1つを返す。
   *
   * ```cpp
   * auto path = g.get_path(goal);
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
   * @note  各要素は行き先頂点番号 (long long) で格納されている。
   *
   * ```cpp
   * for (long long to : g.get_graph()[v]) {
   *   // v -> to の辺
   * }
   * ```
   */
  const std::vector<std::vector<long long>>& get_graph() const { return graph; }
};

#endif  // BFS_HPP
