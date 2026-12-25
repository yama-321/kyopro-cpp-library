# my-lib ドキュメント・取り扱い説明書

[`my-lib`](../my-lib) 内の各 `.hpp` ヘッダファイルに対応するドキュメント一覧です。各ファイルに「概要」「計算量」「使い方」「使用例」「注意点」をまとめています。

## 基本テンプレート・デバッグ

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [template.md](./template.md) | [`my-lib/template.hpp`](../my-lib/template.hpp) | 型エイリアス・定数・マクロ・入出力/補助関数テンプレート |
| [debug.md](./debug.md) | [`my-lib/debug.hpp`](../my-lib/debug.hpp) | `_GLIBCXX_DEBUG` 連動の `debug(...)` マクロとコンテナ出力 |

## アルゴリズム (`algo`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [lis.md](./algo/lis.md) | [`my-lib/algo/lis.hpp`](../my-lib/algo/lis.hpp) | 最長増加部分列（LIS）の復元（狭義・広義対応） |
| [rle.md](./algo/rle.md) | [`my-lib/algo/rle.hpp`](../my-lib/algo/rle.hpp) | ランレングス圧縮（RLE） |

## データ構造 (`ds`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [color_range_set.md](./ds/color_range_set.md) | [`my-lib/ds/color_range_set.hpp`](../my-lib/ds/color_range_set.hpp) | 色付き閉区間 `[l, r]` を管理する区間 set（コールバック対応） |
| [coord_compress.md](./ds/coord_compress.md) | [`my-lib/ds/coord_compress.hpp`](../my-lib/ds/coord_compress.hpp) | 遅延初期化対応の座標圧縮 |
| [ordered_multiset.md](./ds/ordered_multiset.md) | [`my-lib/ds/ordered_multiset.hpp`](../my-lib/ds/ordered_multiset.hpp) | 順序統計木ベースの重複許容 ordered_multiset（`get`・`count`・`erase_one`・ランダムアクセスイテレータ対応） |
| [ordered_set.md](./ds/ordered_set.md) | [`my-lib/ds/ordered_set.hpp`](../my-lib/ds/ordered_set.hpp) | 順序統計木ベースの ordered_set（`get`・ランダムアクセスイテレータ対応） |
| [range_set.md](./ds/range_set.md) | [`my-lib/ds/range_set.hpp`](../my-lib/ds/range_set.hpp) | 閉区間 `[l, r]` を管理する区間 set（`mex`・コールバック対応） |
| [wavelet_matrix.md](./ds/wavelet_matrix.md) | [`my-lib/ds/wavelet_matrix.hpp`](../my-lib/ds/wavelet_matrix.hpp) | 座標圧縮内蔵の静的 Wavelet Matrix（区間 $k$ 番目・出現回数・値域カウント・前後値探索） |

## グラフ・グリッド (`graph`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [bfs.md](./graph/bfs.md) | [`my-lib/graph/bfs.hpp`](../my-lib/graph/bfs.hpp) | 重みなしグラフの幅優先探索（単一・複数始点、経路復元） |
| [dijkstra.md](./graph/dijkstra.md) | [`my-lib/graph/dijkstra.hpp`](../my-lib/graph/dijkstra.hpp) | 非負重みグラフのダイクストラ法（単一・複数始点、経路復元） |
| [euler_tour.md](./graph/euler_tour.md) | [`my-lib/graph/euler_tour.hpp`](../my-lib/graph/euler_tour.hpp) | 部分木クエリ専用のオイラーツアー（`in`・`out`・`tour` 取得） |
| [grid.md](./graph/grid.md) | [`my-lib/graph/grid.hpp`](../my-lib/graph/grid.hpp) | 4/8方向配列・範囲判定・2〜4次元 ⇔ 1次元インデックス変換 |
| [scc_dag.md](./graph/scc_dag.md) | [`my-lib/graph/scc_dag.hpp`](../my-lib/graph/scc_dag.hpp) | AtCoder Library の `scc_graph` 完全互換ラッパー（所属 ID・正辺/逆辺縮約 DAG 取得対応） |

## 数学・整数論・幾何 (`math`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [arg_sort.md](./math/arg_sort.md) | [`my-lib/math/arg_sort.hpp`](../my-lib/math/arg_sort.hpp) | 整数座標の誤差なし偏角ソート・偏角比較 |
| [base.md](./math/base.md) | [`my-lib/math/base.hpp`](../my-lib/math/base.hpp) | 2〜36進数・任意桁数の文字列進数変換 |
| [comb.md](./math/comb.md) | [`my-lib/math/comb.hpp`](../my-lib/math/comb.hpp) | 二項係数・順列・重複組み合わせ・階乗（`modint` / 整数型対応） |
| [ext_gcd.md](./math/ext_gcd.md) | [`my-lib/math/ext_gcd.hpp`](../my-lib/math/ext_gcd.hpp) | 拡張ユークリッドの互除法 |
| [prime.md](./math/prime.md) | [`my-lib/math/prime.hpp`](../my-lib/math/prime.hpp) | 単発の素数判定・約数全列挙・素因数分解 |
| [sieve.md](./math/sieve.md) | [`my-lib/math/sieve.hpp`](../my-lib/math/sieve.hpp) | エラトステネスの篩（素数表・素数列挙） |

## 文字列 (`string`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [lcs_bitset.md](./string/lcs_bitset.md) | [`my-lib/string/lcs_bitset.hpp`](../my-lib/string/lcs_bitset.hpp) | bitset 高速化 + Hirschberg 法による最長共通部分列（LCS）復元 |
