# ダイクストラ法 (`graph/dijkstra.hpp`)

対応ヘッダ: [`my-lib/graph/dijkstra.hpp`](../../my-lib/graph/dijkstra.hpp)

## 概要

**非負の重み付きグラフ**に対して、単一始点（初期コスト指定可）・複数始点からの最短距離計算および最短経路復元を行うダイクストラ法のクラステンプレートです。

優先度付きキュー（二分ヒープ）を用いた標準的な実装で、頂点番号は `0`-indexed（ $[0, n - 1]$ ）で扱います。

## 計算量

頂点数を $V$、辺数を $E$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `dijkstra(n)` | $O(V)$ | |
| `add_edge` / `add_undirected_edge` | 償却 $O(1)$ | |
| `build(start, init_cost)` | $O((V + E) \log V)$ | 厳密には $O((V + E) \log E)$ |
| `build(starts)` | $O((V + E + \lvert \text{starts} \rvert) \log V)$ | |
| `dist(v)` / `dists()` / `reachable(v)` / `get_graph()` | $O(1)$ | |
| `get_path(goal)` | $O(\text{経路長})$（最悪 $O(V)$） | |

- **空間計算量**: $O(V + E)$

## 使い方

### インクルード

```cpp
#include "graph/dijkstra.hpp"
```

### クラス宣言・内部型・定数

```cpp
template <typename T = long long>
class dijkstra;
```

- `struct Edge { long long to; T cost; };` — 内部の辺表現
- `static constexpr T INF = std::numeric_limits<T>::max() / 4;` — 到達不可を表す定数（`long long` のとき約 $2.3 \times 10^{18}$）

### メソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `dijkstra()` / `explicit dijkstra(long long n)` | 頂点数 `n` の空グラフを構築する（`0`-indexed） |
| `void add_edge(long long from, long long to, T cost)` | 重み `cost`（非負）の有向辺 `from -> to` を追加する |
| `void add_undirected_edge(long long u, long long v, T cost)` | 重み `cost`（非負）の無向辺 `u <-> v` を追加する |
| `void build(long long start, T init_cost = 0)` | 単一始点 `start`（初期コスト `init_cost`）から全頂点への最短距離を計算する |
| `void build(const std::vector<long long>& starts)` | 複数始点 `starts`（すべて初期コスト 0）から全頂点への最短距離を計算する |
| `T dist(long long v) const` | 頂点 `v` までの最短距離を返す（到達不可なら `INF`） |
| `const std::vector<T>& dists() const` | 全頂点の最短距離配列への定数参照を返す |
| `bool reachable(long long v) const` | 頂点 `v` が始点から到達可能か（`dist(v) != INF`）判定する |
| `std::vector<long long> get_path(long long goal) const` | 始点から `goal` までの最短経路（頂点列）を復元して返す（到達不可なら空配列） |
| `const std::vector<std::vector<Edge>>& get_graph() const` | 内部の隣接リストへの定数参照を返す |

## 使用例

```cpp
#include <iostream>
#include <vector>
#include "graph/dijkstra.hpp"

int main() {
  long long n = 4;
  dijkstra<long long> g(n);
  g.add_edge(0, 1, 5);
  g.add_edge(1, 3, 2);
  g.add_edge(0, 2, 2);
  g.add_edge(2, 1, 1);

  // 単一始点（初期コスト 0）
  g.build(0);
  if (g.reachable(3)) {
    std::cout << "dist = " << g.dist(3) << "\n";  // 5 (0 -> 2 -> 1 -> 3)
    for (long long v : g.get_path(3)) std::cout << v << " ";
    std::cout << "\n";
  }

  // 頂点重みがある場合（始点の重みを init_cost に渡す）
  std::vector<long long> a = {10, 20, 30, 40};
  dijkstra<long long> vg(n);
  vg.add_edge(0, 1, a[1]);  // 遷移先の頂点重みを辺コストにする
  vg.build(0, a[0]);        // 始点の重み a[0] を初期コストとして開始
  std::cout << "vertex-weighted dist(1) = " << vg.dist(1) << "\n";  // 30
}
```

## 注意点

- **負の辺重みは禁止**: 辺の重み `cost` は必ず非負（`cost >= 0`）である必要があります。負辺が含まれると誤った距離が出たり、負閉路で無限ループに陥ったりします。
- **到達不可の値は `dijkstra<T>::INF`**: [`bfs.hpp`](./bfs.md) の `-1` や [`template.hpp`](../template.md) の `LINF` とは値が異なります。到達判定は `g.reachable(v)` を使うか、`dijkstra<T>::INF` と比較してください。
- **オーバーフローと型選択**: `INF` は `std::numeric_limits<T>::max() / 4` です。`T = int` の場合 `INF` は約 $5.36 \times 10^8$ しかないため、通常はデフォルトの `dijkstra<long long>` を使用してください。また、実際の最短距離が `INF` 以上にならないよう注意してください。
- **頂点番号は `0`-indexed**: $0 \le v < n$ の範囲で指定してください（範囲外チェックはありません）。
- **複数始点版と初期コスト**: `build(const std::vector<long long>& starts)` ではすべての始点の初期コストが `0` になります。始点ごとに異なる初期コストを設定したい場合は、超頂点を用意して各始点へ重み付き有向辺を張ってください。
- **最短経路の一意性**: 最短経路が複数ある場合、`get_path(goal)` はそのうちのいずれか1つを返します。
