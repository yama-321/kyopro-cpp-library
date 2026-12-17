# 順序統計木 / ordered_set (`ds/ordered_set.hpp`)

対応ヘッダ: [`my-lib/ds/ordered_set.hpp`](../../my-lib/ds/ordered_set.hpp)

## 概要

GCC の拡張ライブラリ（`__gnu_pbds::tree` + `tree_order_statistics_node_update`）をラップし、`std::set` とほぼ同じインターフェースに **0-indexed での $k$ 番目要素取得 (`get`)** と **ランダムアクセスイテレータ** を追加した平衡二分探索木です。

イテレータ同士の減算 `it - os.begin()` や `os.lower_bound(x) - os.begin()` によって、ある値未満の要素数（順位）を $O(\log N)$ で取得でき、さらに `it + k` や `os.begin()[k]` のようなランダムアクセス操作も $O(\log N)$ で行えます。

## 計算量

要素数を $N$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `insert` / `emplace` / `erase(x)` / `erase(pos)` | $O(\log N)$ | 範囲版は操作要素数を $k$ として $O(k \log N)$ |
| `find` / `count` / `contains` / `lower_bound` / `upper_bound` / `equal_range` | $O(\log N)$ | |
| `get(i)` | $O(\log N)$ | 0-indexed で $i$ 番目の要素を取得 |
| イテレータの `++` / `--` | 償却 $O(1)$ | 最悪 $O(\log N)$ |
| イテレータの `+=` / `-=` / `+` / `-` / `[]` / `<=>` | $O(\log N)$ | `+= 0`, `+= 1`, `+= -1` は定数ステップ |
| `size()` / `empty()` / `swap()` | $O(1)$ | |
| `clear()` / コンテナ同士の比較 (`==`, `<=>`) | $O(N)$ | |

- **空間計算量**: $O(N)$

## 使い方

### インクルード

```cpp
#include "ds/ordered_set.hpp"
```

### テンプレート引数

```cpp
template <typename T, typename Compare = std::less<T>>
class ordered_set;
```

- `T`: 格納する要素の型
- `Compare`: 比較関数オブジェクト（デフォルトは `std::less<T>`。降順にする場合は `std::greater<T>` など）

### 主なメソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `ordered_set()` / `ordered_set(comp)` / `ordered_set(first, last)` / `ordered_set(init)` | コンストラクタ（初期化子リスト代入 `operator=` も対応） |
| `begin()` / `end()` / `cbegin()` / `cend()` / `rbegin()` / `rend()` / `crbegin()` / `crend()` | ランダムアクセスイテレータ・逆イテレータを返す |
| `empty()` / `size()` | 空判定・要素数の取得 |
| `clear()` | 全要素を削除する |
| `insert(x)` / `insert(first, last)` / `insert(init)` / `emplace(args...)` | 要素を挿入する（単一挿入は `{iterator, bool}` を返す） |
| `erase(pos)` / `erase(first, last)` / `erase(x)` | 要素を削除する |
| `swap(other)` | 他の `ordered_set` と内容を交換する |
| `count(x)` / `contains(x)` / `find(x)` | 要素の検索・存在確認 |
| `lower_bound(x)` / `upper_bound(x)` / `equal_range(x)` | 二分探索による位置の取得 |
| `get(i)` | 0-indexed で $i$ 番目の要素への `const T&` を返す |
| `==`, `!=`, `<`, `<=`, `>`, `>=`, `<=>` | コンテナ同士の辞書順比較（C++20） |

## 使用例

```cpp
#include <functional>
#include <iostream>
#include "ds/ordered_set.hpp"

int main() {
  ordered_set<int> os = {10, 30, 20, 40};
  os.insert(25);
  os.erase(30);  // {10, 20, 25, 40}

  // 0-indexed で k 番目の要素を取得
  std::cout << "get(2) = " << os.get(2) << "\n";  // 25

  // 25 未満の要素数（順位）をイテレータの差分で計算
  auto rank = os.lower_bound(25) - os.begin();
  std::cout << "count(< 25) = " << rank << "\n";  // 2

  // ランダムアクセスイテレータ操作
  auto it = os.begin() + 1;
  std::cout << "*it = " << *it << ", it[2] = " << it[2] << "\n";  // 20, 40

  // 降順 ordered_set
  ordered_set<int, std::greater<int>> desc = {1, 5, 3};
  std::cout << "largest = " << desc.get(0) << "\n";  // 5
}
```

## 注意点

- **GCC / libstdc++ 専用**: 内部で `<ext/pb_ds/assoc_container.hpp>` および `<ext/pb_ds/tree_policy.hpp>` を使用しているため、GCC（libstdc++）環境が必要です（AtCoder などのジャッジ環境では利用可能）。
- **C++ バージョン**: `<compare>`, `<concepts>`, `requires` 節、三方比較演算子 `<=>` を使用しているため **C++20 以上**が必要です。
- **重複要素は保持しない**: `std::set` と同様にキーは一意です。重複を許す多重集合（multiset）として使いたい場合は [`ordered_multiset.hpp`](./ordered_multiset.md) を使用してください（`std::less_equal<T>` を渡すと `erase` や `order_of_key` の挙動が壊れるため非推奨）。
- **`get(i)` およびイテレータ演算の範囲チェック**: `get(i)` では `0 <= i < size()`、イテレータの `+=` / `-=` では移動後の位置が `0 <= idx <= size()` であることを `assert` で検査します。
- **`swap` やムーブ後のイテレータ**: `Iterator` は内部 `tree` へのポインタを保持しているため、コンテナをムーブ・破棄した後のイテレータや、`swap` を跨いだイテレータは使用しないでください。
