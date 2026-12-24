# 幅優先探索 / BFS (`graph/bfs.hpp`)

対応ヘッダ: [`my-lib/graph/bfs.hpp`](../../my-lib/graph/bfs.hpp)

## 概要

重みなしグラフ（すべての辺の重みが 1 のグラフ）に対して、単一始点・複数始点からの最短距離計算および最短経路復元を行うクラスです。

頂点番号は `0`-indexed（ $[0, n - 1]$ ）で扱い、到達不可能な頂点の距離は `-1` として表されます。

## 計算量

頂点数を $V$、辺数を $E$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `bfs(n)` | $O(V)$ | |
| `add_edge` / `add_undirected_edge` | 償却 $O(1)$ | |
| `build(start)` | $O(V + E)$ | |
| `build(starts)` | $O(V + E + \lvert \text{starts} \rvert)$ | |
| `dist(v)` / `dists()` / `reachable(v)` / `get_graph()` | $O(1)$ | |
| `get_path(goal)` | $O(\text{dist}(\text{goal}))$（最悪 $O(V)$ ） | |

- **空間計算量**: $O(V + E)$

## 使い方

### インクルード

```cpp
#include "graph/bfs.hpp"
```

### メソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `bfs()` / `explicit bfs(long long n)` | 頂点数 `n` の空グラフを構築する（`0`-indexed） |
| `void add_edge(long long from, long long to)` | 有向辺 `from -> to` を追加する |
| `void add_undirected_edge(long long u, long long v)` | 無向辺 `u <-> v` を追加する |
| `void build(long long start)` | 単一始点 `start` から全頂点への最短距離・経路木を計算する |
| `void build(const std::vector<long long>& starts)` | 複数始点 `starts`（すべて距離 0）から全頂点への最短距離・経路木を計算する |
| `long long dist(long long v) const` | 頂点 `v` までの最短距離を返す（到達不可なら `-1`） |
| `const std::vector<long long>& dists() const` | 全頂点の最短距離配列への定数参照を返す |
| `bool reachable(long long v) const` | 頂点 `v` が始点から到達可能か（`dist(v) != -1`）判定する |
| `std::vector<long long> get_path(long long goal) const` | 始点から `goal` までの最短経路（頂点列）を復元して返す（到達不可なら空配列） |
| `const std::vector<std::vector<long long>>& get_graph() const` | 内部の隣接リストへの定数参照を返す |

## 使用例

```cpp
#include <iostream>
#include <vector>
#include "graph/bfs.hpp"

int main() {
  long long n = 5;
  bfs g(n);
  g.add_undirected_edge(0, 1);
  g.add_undirected_edge(1, 2);
  g.add_undirected_edge(0, 3);
  g.add_undirected_edge(3, 4);

  // 単一始点 BFS
  g.build(0);
  if (g.reachable(4)) {
    std::cout << "dist(0 -> 4) = " << g.dist(4) << "\n";  // 2
    auto path = g.get_path(4);                            // {0, 3, 4}
    for (long long v : path) std::cout << v << " ";
    std::cout << "\n";
  }

  // 複数始点 BFS（始点を変えて何度でも呼び直せる）
  g.build({0, 2});
  std::cout << "multi dist(1) = " << g.dist(1) << "\n";  // 1
}
```

## 注意点

- **頂点番号は `0`-indexed**: すべての頂点番号は $0 \le v < n$ である必要があります。範囲外チェックは行わないため、1-indexed の入力は必ず `-1` してください。
- **`build()` を実行してから参照すること**: `build()` を呼ぶ前はすべての頂点の距離が `-1` です。始点を変えて `build()` を再実行すると距離と経路情報は毎回リセットされます。
- **複数始点 BFS の仕様**:
  - `starts` に同じ頂点が重複して含まれていても安全にスキップされます。
  - `get_path(goal)` は、最も近い始点のうちの1つから `goal` までの最短経路を返します。
- **最短経路の一意性**: 最短経路が複数存在する場合、`get_path(goal)` はそのうちのいずれか1つを返します。
- **重み付きグラフには非対応**: すべての辺の重みが 1 であるグラフ専用です。非負の重み付きグラフでは [`dijkstra.hpp`](./dijkstra.md) を使用してください。
