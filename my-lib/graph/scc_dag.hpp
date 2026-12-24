#ifndef SCC_DAG_HPP
#define SCC_DAG_HPP

#include <algorithm>
#include <atcoder/scc>
#include <cassert>
#include <utility>
#include <vector>

/**
 * @brief AtCoder Library の scc_graph と完全互換な強連結成分分解 + DAG 縮約ラッパー
 * @note  頂点番号は 0-indexed ([0, n - 1])。
 *        atcoder::scc_graph と同じインターフェース（コンストラクタ / add_edge / scc）
 *        に加え、分解済みグループ・頂点所属 ID・縮約後の正辺/逆辺 DAG を
 *        遅延構築・キャッシュ付きで取得できる。
 *
 * ```cpp
 * scc_dag g(n);
 * g.add_edge(0, 1);
 * g.add_edge(1, 0);
 * g.add_edge(1, 2);
 * auto groups = g.scc();
 * int id0 = g.get_id(0);
 * const auto& dag = g.get_dag();
 * const auto& rdag = g.get_rev_dag();
 * ```
 */
class scc_dag {
 private:
  int n = 0;
  mutable atcoder::scc_graph internal;
  std::vector<std::pair<int, int>> edges;

  mutable bool built = false;
  mutable std::vector<std::vector<int>> groups;
  mutable std::vector<int> comp_id;

  mutable bool dag_unique_built = false;
  mutable std::vector<std::vector<int>> dag_unique;
  mutable bool dag_multi_built = false;
  mutable std::vector<std::vector<int>> dag_multi;

  mutable bool rev_dag_unique_built = false;
  mutable std::vector<std::vector<int>> rev_dag_unique;
  mutable bool rev_dag_multi_built = false;
  mutable std::vector<std::vector<int>> rev_dag_multi;

  void ensure_scc() const {
    if (built) return;
    groups = internal.scc();
    comp_id.assign(n, -1);
    const int k = static_cast<int>(groups.size());
    for (int i = 0; i < k; ++i) {
      for (int v : groups[i]) {
        comp_id[v] = i;
      }
    }
    built = true;
  }

  void build_dag(std::vector<std::vector<int>>& dst, bool rev,
                 bool unique_edges) const {
    ensure_scc();
    const int k = static_cast<int>(groups.size());
    dst.assign(k, {});
    for (const auto& [from, to] : edges) {
      int u = comp_id[from];
      int v = comp_id[to];
      if (u == v) continue;
      if (rev) {
        dst[v].push_back(u);
      } else {
        dst[u].push_back(v);
      }
    }
    if (unique_edges) {
      for (auto& adj : dst) {
        std::sort(adj.begin(), adj.end());
        adj.erase(std::unique(adj.begin(), adj.end()), adj.end());
      }
    }
  }

 public:
  scc_dag() : n(0), internal(0) {}

  /**
   * @brief 頂点数 n の空グラフを構築する
   * @note  頂点番号は 0-indexed ([0, n - 1])。n >= 0 であること。
   *
   * ```cpp
   * scc_dag g(n);
   * ```
   */
  explicit scc_dag(int n) : n(n), internal(n) { assert(n >= 0); }

  /**
   * @brief 有向辺 (from -> to) を追加する
   * @note  0 <= from < n かつ 0 <= to < n であること。
   *        scc() 実行後に呼び出した場合はキャッシュが自動で無効化される。
   *
   * ```cpp
   * g.add_edge(u, v);
   * ```
   */
  void add_edge(int from, int to) {
    assert(0 <= from && from < n);
    assert(0 <= to && to < n);
    internal.add_edge(from, to);
    edges.emplace_back(from, to);
    built = false;
    dag_unique_built = false;
    dag_multi_built = false;
    rev_dag_unique_built = false;
    rev_dag_multi_built = false;
  }

  /**
   * @brief 強連結成分分解を実行し、トポロジカル順のグループ配列を返す
   * @note  atcoder::scc_graph::scc() と完全互換。計算量 O(N + M)。
   *        辺の追加がなければキャッシュ済みの結果を返す。
   *
   * ```cpp
   * auto groups = g.scc();
   * ```
   */
  std::vector<std::vector<int>> scc() {
    ensure_scc();
    return groups;
  }

  /**
   * @brief 分解済みのグループ配列（DAG 頂点 i -> 元の頂点リスト）を取得する
   * @note  計算量 O(1)（scc() 未実行時は初回のみ O(N + M) で自動分解）。
   *
   * ```cpp
   * const auto& groups = g.get_groups();
   * ```
   */
  const std::vector<std::vector<int>>& get_groups() const {
    ensure_scc();
    return groups;
  }

  /**
   * @brief 元の頂点 v が属する DAG 頂点番号を取得する
   * @note  計算量 O(1)（scc() 未実行時は初回のみ O(N + M) で自動分解）。
   *        0 <= v < n であること。
   *
   * ```cpp
   * int id = g.get_id(v);
   * ```
   */
  int get_id(int v) const {
    assert(0 <= v && v < n);
    ensure_scc();
    return comp_id[v];
  }

  /**
   * @brief 縮約後の DAG（正辺）の隣接リストを取得する
   * @note  同一成分内の自己ループは常に除外される。
   *        unique_edges == true（デフォルト）のとき多重辺を除去し、
   *        初回 O(N + M log M)、2回目以降 O(1)。
   *        unique_edges == false のとき初回 O(N + M)、2回目以降 O(1)。
   *
   * ```cpp
   * const auto& dag = g.get_dag();
   * const auto& raw_dag = g.get_dag(false);
   * ```
   */
  const std::vector<std::vector<int>>& get_dag(bool unique_edges = true) const {
    if (unique_edges) {
      if (!dag_unique_built) {
        build_dag(dag_unique, false, true);
        dag_unique_built = true;
      }
      return dag_unique;
    } else {
      if (!dag_multi_built) {
        build_dag(dag_multi, false, false);
        dag_multi_built = true;
      }
      return dag_multi;
    }
  }

  /**
   * @brief 縮約後の逆辺 DAG の隣接リストを取得する
   * @note  同一成分内の自己ループは常に除外される。
   *        unique_edges == true（デフォルト）のとき多重辺を除去し、
   *        初回 O(N + M log M)、2回目以降 O(1)。
   *        unique_edges == false のとき初回 O(N + M)、2回目以降 O(1)。
   *
   * ```cpp
   * const auto& rdag = g.get_rev_dag();
   * const auto& raw_rdag = g.get_rev_dag(false);
   * ```
   */
  const std::vector<std::vector<int>>& get_rev_dag(
      bool unique_edges = true) const {
    if (unique_edges) {
      if (!rev_dag_unique_built) {
        build_dag(rev_dag_unique, true, true);
        rev_dag_unique_built = true;
      }
      return rev_dag_unique;
    } else {
      if (!rev_dag_multi_built) {
        build_dag(rev_dag_multi, true, false);
        rev_dag_multi_built = true;
      }
      return rev_dag_multi;
    }
  }
};

#endif  // SCC_DAG_HPP
