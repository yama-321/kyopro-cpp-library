# 強連結成分分解・DAG 縮約 (`graph/scc_dag.hpp`)

対応ヘッダ: [`my-lib/graph/scc_dag.hpp`](../../my-lib/graph/scc_dag.hpp)

## 概要

AtCoder Library (ACL) の `atcoder::scc_graph` と同じ操作インターフェースを保ったまま、型を `long long` に統一し、強連結成分（SCC）の縮約後 DAG を扱いやすくするためのラッパークラスです。

`atcoder::scc_graph` と同じコンストラクタ・`add_edge`・`scc` に加え、分解済みのグループ配列への定数参照（`get_groups`）、元の頂点から DAG 頂点番号への変換（`get_id`）、縮約後の正辺・逆辺 DAG の隣接リスト（`get_dag` / `get_rev_dag`）を遅延構築・キャッシュ付きで取得できます。

頂点番号は `0`-indexed（ $[0, n - 1]$ ）で扱います。

## 計算量

頂点数を $N$、辺数を $M$ とします。

| 操作 | 時間計算量（初回 / 2回目以降） | 備考 |
| :--- | :--- | :--- |
| `scc_dag(n)` | $O(1)$ | |
| `add_edge(from, to)` | 償却 $O(1)$ | 既存キャッシュを無効化 |
| `scc()` | $O(N + M)$ / $O(N)$ | 戻り値は値コピー（ACL 互換） |
| `get_groups()` | $O(1)$ / $O(1)$ | `scc()` 未実行時は初回のみ $O(N + M)$ で自動分解 |
| `get_id(v)` | $O(1)$ / $O(1)$ | `scc()` 未実行時は初回のみ $O(N + M)$ で自動分解 |
| `get_dag(true)`（デフォルト） | $O(N + M \log M)$ / $O(1)$ | 多重辺を除去し、各隣接リストを昇順に整列 |
| `get_dag(false)` | $O(N + M)$ / $O(1)$ | 多重辺を保持（同一成分内の自己ループは除外） |
| `get_rev_dag(true)`（デフォルト） | $O(N + M \log M)$ / $O(1)$ | 逆辺 DAG。多重辺を除去し、各隣接リストを昇順に整列 |
| `get_rev_dag(false)` | $O(N + M)$ / $O(1)$ | 逆辺 DAG。多重辺を保持（同一成分内の自己ループは除外） |

- **空間計算量**: $O(N + M)$

## 使い方

### インクルード

```cpp
#include "graph/scc_dag.hpp"
```

### メソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `scc_dag()` / `explicit scc_dag(long long n)` | 頂点数 `n` の空グラフを構築する（`0`-indexed、要 `0 <= n <= INT_MAX`） |
| `void add_edge(long long from, long long to)` | 有向辺 `from -> to` を追加する（`0 <= from, to < n`） |
| `std::vector<std::vector<long long>> scc()` | 強連結成分分解を行い、トポロジカル順のグループ配列を返す |
| `const std::vector<std::vector<long long>>& get_groups() const` | 分解済みのグループ配列（DAG 頂点 `i` → 元の頂点リスト）を取得する |
| `long long get_id(long long v) const` | 元の頂点 `v` が属する DAG 頂点番号を取得する（`0 <= v < n`） |
| `const std::vector<std::vector<long long>>& get_dag(bool unique_edges = true) const` | 縮約後の正辺 DAG の隣接リストを取得する。デフォルトで多重辺を除去 |
| `const std::vector<std::vector<long long>>& get_rev_dag(bool unique_edges = true) const` | 縮約後の逆辺 DAG の隣接リストを取得する。デフォルトで多重辺を除去 |

## 使用例

```cpp
#include <iostream>
#include <vector>
#include "graph/scc_dag.hpp"

int main() {
  long long n = 5;
  scc_dag g(n);
  // 成分 {0, 1} -> 成分 {2, 3} -> 成分 {4}
  g.add_edge(0, 1);
  g.add_edge(1, 0);
  g.add_edge(0, 2);
  g.add_edge(1, 3);  // 成分間の多重辺
  g.add_edge(2, 3);
  g.add_edge(3, 2);
  g.add_edge(2, 4);

  // ACL の scc_graph と同じように scc() を呼べる
  auto scc_res = g.scc();
  const auto& groups = g.get_groups();
  const auto& dag = g.get_dag();         // 多重辺除去済み（デフォルト）
  const auto& rdag = g.get_rev_dag();    // 逆辺 DAG（多重辺除去済み）

  long long k = static_cast<long long>(groups.size());  // 3
  std::cout << "components = " << k << "\n";
  std::cout << "id(0) == id(1): " << (g.get_id(0) == g.get_id(1)) << "\n";

  // 縮約後 DAG 上の DP（DAG 頂点番号は既にトポロジカル順: u < v）
  std::vector<long long> dp(k, 0);
  for (long long u = 0; u < k; ++u) {
    dp[u] += static_cast<long long>(groups[u].size());
    for (long long v : dag[u]) {
      dp[v] = std::max(dp[v], dp[u]);
    }
  }
  std::cout << "max reachable vertices = " << dp[g.get_id(4)] << "\n";  // 5

  // 逆辺 DAG で直前の強連結成分を辿る
  for (long long prev : rdag[g.get_id(4)]) {
    std::cout << "parent comp of 4 = " << prev << "\n";
  }
}
```

## 注意点

- **AtCoder Library (ACL) が必要**: 内部で `<atcoder/scc>` の `atcoder::scc_graph` を使用しているため、ACL がインクルードパス上にある環境が必要です。また `scc()` の戻り値型は `std::vector<std::vector<long long>>` に統一しているため、`auto` または `vector<vector<long long>>` で受け取ってください（頂点数は内部 ACL の制約により $0 \le n \le \text{INT\_MAX}$ ）。
- **頂点番号は `0`-indexed**: `add_edge` および `get_id` の頂点番号は $0 \le v < n$ である必要があります（範囲外は `assert` で異常終了します）。
- **トポロジカル順の保証**: `atcoder::scc_graph::scc()` の仕様により、縮約後の DAG 辺 $u \to v$ は常に $u < v$ を満たします（逆辺 DAG では $v \to u$ で $v > u$）。そのまま昇順（または降順）ループで DAG 上の DP が書けます。
- **自己ループと多重辺の扱い**:
  - 同一の強連結成分内に閉じる辺（`get_id(from) == get_id(to)`）は、`unique_edges` の真偽にかかわらず常に DAG から除外されます。
  - 異なる成分間の多重辺は `unique_edges = true`（デフォルト）で除去され、`unique_edges = false` で元の辺の本数分そのまま残ります。
- **`scc()` 実行後の `add_edge()`**: `scc()` や `get_dag()` の呼び出し後に `add_edge()` で辺を追加した場合、内部キャッシュは自動で無効化され、次の参照時に再計算されます。そのため、辺追加前に受け取った `get_groups()` / `get_dag()` / `get_rev_dag()` の参照を辺追加後に使い回さないでください。
- **`unique_edges = true` と `false` の併用**: 両方のキャッシュを別々に保持しているため、交互に呼び出しても 2 回目以降は $O(1)$ で取得でき、返却済み参照も無効化されません。
