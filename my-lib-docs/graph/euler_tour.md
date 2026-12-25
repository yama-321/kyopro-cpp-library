# オイラーツアー（部分木クエリ専用） (`graph/euler_tour.hpp`)

対応ヘッダ: [`my-lib/graph/euler_tour.hpp`](../../my-lib/graph/euler_tour.hpp)

## 概要

根付き木に対して行きがけ順（DFS プレオーダー）のオイラーツアーを構築し、**部分木クエリ**を配列の連続区間クエリに変換するシンプルなクラスです。

各頂点 $v$ に対して入時刻 `in[v]`・出時刻 `out[v]` と行きがけ順の頂点列 `tour`（長さ $N$）を計算します。頂点 $v$ を根とする部分木の頂点集合は、半開区間 $[ \text{in}[v], \text{out}[v] )$ に1対1で対応し、`tour[in[v]] == v` が常に成り立ちます。

## 計算量

頂点数を $N$ とします（木なので辺数は $N - 1$）。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `euler_tour(n)` | $O(N)$ | |
| `add_edge(u, v)` | 償却 $O(1)$ | |
| `build(root)` | $O(N)$ | 再帰 DFS |
| `get_in()` / `get_out()` / `get_tour()` | $O(1)$ | 定数参照を返す |

- **空間計算量**: $O(N)$

## 使い方

### インクルード

```cpp
#include "graph/euler_tour.hpp"
```

### メソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `euler_tour()` / `explicit euler_tour(long long n)` | 頂点数 `n` の空グラフを構築する（`0`-indexed） |
| `void add_edge(long long u, long long v)` | 無向辺 `u <-> v` を追加する |
| `void build(long long root = 0)` | 頂点 `root` を根としてオイラーツアーを構築する（根を変えて再実行可能） |
| `const std::vector<long long>& get_in() const` | 各頂点の入時刻配列 `in` への定数参照を返す |
| `const std::vector<long long>& get_out() const` | 各頂点の出時刻配列 `out` への定数参照を返す（半開区間 $[ \text{in}[v], \text{out}[v] )$ の右端） |
| `const std::vector<long long>& get_tour() const` | 行きがけ順の頂点列 `tour`（長さ $N$）への定数参照を返す |

## 使用例

```cpp
#include <iostream>
#include <vector>
#include "graph/euler_tour.hpp"

int main() {
  long long n = 5;
  euler_tour g(n);
  g.add_edge(0, 1);
  g.add_edge(0, 2);
  g.add_edge(1, 3);
  g.add_edge(1, 4);

  g.build(0);  // 根 0 で構築（引数省略時も 0）

  const auto& in = g.get_in();
  const auto& out = g.get_out();
  const auto& tour = g.get_tour();

  // 頂点ごとの重みを tour 順に並べると、部分木和が区間和になる
  std::vector<long long> w = {10, 20, 30, 40, 50};
  std::vector<long long> arr(n);
  for (long long i = 0; i < n; ++i) arr[i] = w[tour[i]];

  // 頂点 1 の部分木（頂点 1, 3, 4）の重みの和
  long long sub_sum = 0;
  for (long long i = in[1]; i < out[1]; ++i) sub_sum += arr[i];
  std::cout << "subtree_sum(1) = " << sub_sum << "\n";  // 110
}
```

## 注意点

- **木専用**: 閉路を含む一般グラフでは `to == p` のみで親への逆戻りを防いでいるため無限再帰になります。必ず木（または森の連結成分）に対して使用してください。
- **頂点番号は `0`-indexed**: すべての頂点番号は $0 \le v < n$ である必要があります。
- **部分木は半開区間 $[ \text{in}[v], \text{out}[v] )$**: `out[v]` は部分木に含まれない右端インデックスです（部分木のサイズは `out[v] - in[v]`）。セグメント木や Fenwick Tree、[`wavelet_matrix.hpp`](../ds/wavelet_matrix.md) などの半開区間クエリにそのまま渡せます。
- **`build()` を実行してから参照すること**: `build()` を呼ぶ前は `in`, `out` はすべて `-1`、`tour` は空です。また、根から到達できない頂点がある場合、それらの `in[v]`, `out[v]` は `-1` のまま残ります。
- **再帰実装**: シンプルな再帰 DFS のため、極端に深いパスグラフ（ $N \ge 2 \times 10^5$ 程度）をスタックサイズ制限が厳しいローカル環境で実行する場合は、`ulimit -s unlimited` 等でスタック上限に注意してください（AtCoder 等のジャッジ環境では通常問題ありません）。
