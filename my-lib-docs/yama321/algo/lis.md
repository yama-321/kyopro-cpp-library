# 最長増加部分列 / LIS (`yama321/algo/lis.hpp`)

対応ヘッダ: [`my-lib/yama321/algo/lis.hpp`](../../../my-lib/yama321/algo/lis.hpp)

## 概要

配列や文字列などのコンテナに対し、最長増加部分列（Longest Increasing Subsequence: LIS）を **1つ復元して返す** 関数テンプレートです。

二分探索を用いた動的計画法と復元用の直前インデックス配列によって実装されており、狭義単調増加（`<`）と広義単調増加（`<=`）の両方に対応しています。

## 計算量

要素数を $N$ とします。

| 項目 | 計算量 |
| :--- | :--- |
| 時間計算量 | $O(N \log N)$ |
| 空間計算量 | $O(N)$ |

## 使い方

### インクルード

```cpp
#include "yama321/algo/lis.hpp"
```

### 関数シグネチャ

```cpp
template <typename Container>
std::vector<typename Container::value_type> lis(const Container& a,
                                                bool strict = true);
```

- **引数**
  - `a`: 対象のコンテナ（`std::vector`, `std::string`, `std::array`, `std::deque` など、`value_type` と `size()` と範囲 for 文に対応するもの）
  - `strict`:
    - `true`（デフォルト）: 狭義単調増加（ $x_1 < x_2 < \dots < x_k$ ）
    - `false`: 広義単調増加（ $x_1 \le x_2 \le \dots \le x_k$ ）
- **戻り値**
  - 最長増加部分列の要素列を格納した `std::vector<T>`。
  - 空のコンテナが渡された場合は空の `std::vector<T>` を返します。
  - 長さだけが必要な場合は `lis(a).size()` を参照します。

## 使用例

```cpp
#include <iostream>
#include <string>
#include <vector>
#include "yama321/algo/lis.hpp"

int main() {
  std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};

  // 狭義単調増加（デフォルト）
  auto res = lis(a);
  // 例: {1, 4, 5, 6} または {1, 4, 5, 9}（長さ 4）
  std::cout << "length = " << res.size() << "\n";

  // 広義単調増加（同じ値も許容）
  auto res_weak = lis(a, false);
  // 例: {1, 1, 2, 6} など（長さ 4）

  // 文字列にもそのまま使える
  std::string s = "cabde";
  auto res_str = lis(s);  // {'a', 'b', 'd', 'e'}
}
```

## 注意点

- **復元結果の一意性**: 最長増加部分列が複数存在する場合、そのうちのいずれか1つを返します（辞書順最小などの特定条件は保証されません）。
- **要素型の要件**: 要素型 `Container::value_type` は `<` 演算子による比較とコピーが可能である必要があります。
- **生配列・文字列リテラルは直接渡せない**: テンプレート内で `typename Container::value_type` を参照しているため、C 配列や `"abc"` のような文字列リテラルは直接渡せません。`std::vector` や `std::string` / `std::string_view` に変換してから渡してください。
- **最長減少部分列（LDS）を求める場合**: 数値配列なら全要素の符号を反転して `lis` を呼ぶか、配列を反転してから `lis` を呼んで結果を反転してください（`strict` の向きに注意）。
- **長さのみ欲しい場合**: 復元用の配列（`vals`, `dp_idx`, `prev`）を $O(N)$ 分確保するため、メモリ制限や定数倍が極めて厳しい問題では長さ専用の実装を検討してください。
