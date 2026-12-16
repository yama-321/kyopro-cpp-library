# my-lib ドキュメント・取り扱い説明書

[`my-lib`](../my-lib) 内の各 `.hpp` ヘッダファイルに対応するドキュメント一覧です。各ファイルに「概要」「計算量」「使い方」「使用例」「注意点」をまとめています。

## 基本テンプレート・デバッグ

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [template.md](./template.md) | [`my-lib/template.hpp`](../my-lib/template.hpp) | 型エイリアス・定数・マクロ・入出力/補助関数テンプレート |
| [debug.md](./debug.md) | [`my-lib/debug.hpp`](../my-lib/debug.hpp) | `_GLIBCXX_DEBUG` 連動の `debug(...)` マクロとコンテナ出力 |

## アルゴリズム (`yama321/algo`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [lis.md](./yama321/algo/lis.md) | [`my-lib/yama321/algo/lis.hpp`](../my-lib/yama321/algo/lis.hpp) | 最長増加部分列（LIS）の復元（狭義・広義対応） |
| [rle.md](./yama321/algo/rle.md) | [`my-lib/yama321/algo/rle.hpp`](../my-lib/yama321/algo/rle.hpp) | ランレングス圧縮（RLE） |

## データ構造 (`yama321/ds`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [color_range_set.md](./yama321/ds/color_range_set.md) | [`my-lib/yama321/ds/color_range_set.hpp`](../my-lib/yama321/ds/color_range_set.hpp) | 色付き閉区間 `[l, r]` を管理する区間 set（コールバック対応） |
| [coord_compress.md](./yama321/ds/coord_compress.md) | [`my-lib/yama321/ds/coord_compress.hpp`](../my-lib/yama321/ds/coord_compress.hpp) | 遅延初期化対応の座標圧縮 |
| [range_set.md](./yama321/ds/range_set.md) | [`my-lib/yama321/ds/range_set.hpp`](../my-lib/yama321/ds/range_set.hpp) | 閉区間 `[l, r]` を管理する区間 set（`mex`・コールバック対応） |

## グラフ・グリッド (`yama321/graph`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [bfs.md](./yama321/graph/bfs.md) | [`my-lib/yama321/graph/bfs.hpp`](../my-lib/yama321/graph/bfs.hpp) | 重みなしグラフの幅優先探索（単一・複数始点、経路復元） |
| [dijkstra.md](./yama321/graph/dijkstra.md) | [`my-lib/yama321/graph/dijkstra.hpp`](../my-lib/yama321/graph/dijkstra.hpp) | 非負重みグラフのダイクストラ法（単一・複数始点、経路復元） |
| [grid.md](./yama321/graph/grid.md) | [`my-lib/yama321/graph/grid.hpp`](../my-lib/yama321/graph/grid.hpp) | 4/8方向配列・範囲判定・2〜4次元 ⇔ 1次元インデックス変換 |

## 数学・整数論・幾何 (`yama321/math`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [arg_sort.md](./yama321/math/arg_sort.md) | [`my-lib/yama321/math/arg_sort.hpp`](../my-lib/yama321/math/arg_sort.hpp) | 整数座標の誤差なし偏角ソート・偏角比較 |
| [base.md](./yama321/math/base.md) | [`my-lib/yama321/math/base.hpp`](../my-lib/yama321/math/base.hpp) | 2〜36進数・任意桁数の文字列進数変換 |
| [comb.md](./yama321/math/comb.md) | [`my-lib/yama321/math/comb.hpp`](../my-lib/yama321/math/comb.hpp) | 二項係数・順列・重複組み合わせ・階乗（`modint` / 整数型対応） |
| [ext_gcd.md](./yama321/math/ext_gcd.md) | [`my-lib/yama321/math/ext_gcd.hpp`](../my-lib/yama321/math/ext_gcd.hpp) | 拡張ユークリッドの互除法 |
| [prime.md](./yama321/math/prime.md) | [`my-lib/yama321/math/prime.hpp`](../my-lib/yama321/math/prime.hpp) | 単発の素数判定・約数全列挙・素因数分解 |
| [sieve.md](./yama321/math/sieve.md) | [`my-lib/yama321/math/sieve.hpp`](../my-lib/yama321/math/sieve.hpp) | エラトステネスの篩（素数表・素数列挙） |

## 文字列 (`yama321/string`)

| ドキュメント | 対応ヘッダ | 概要 |
| :--- | :--- | :--- |
| [lcs_bitset.md](./yama321/string/lcs_bitset.md) | [`my-lib/yama321/string/lcs_bitset.hpp`](../my-lib/yama321/string/lcs_bitset.hpp) | bitset 高速化 + Hirschberg 法による最長共通部分列（LCS）復元 |
