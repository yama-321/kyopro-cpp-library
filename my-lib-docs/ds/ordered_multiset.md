# 順序統計木（多重集合） / ordered_multiset (`ds/ordered_multiset.hpp`)

対応ヘッダ: [`my-lib/ds/ordered_multiset.hpp`](../../my-lib/ds/ordered_multiset.hpp)

## 概要

[`ordered_set.hpp`](./ordered_set.md) を拡張し、各要素に一意の連番 ID を付与することで **重複要素を許す多重集合（`std::multiset` 互換）** として扱えるようにした順序統計木です。

重複を含めた **0-indexed での $k$ 番目要素取得 (`get`)**、ランダムアクセスイテレータによる **順位計算 (`lower_bound(x) - begin()`)** に加えて、ある値の **個数カウント (`count(x)`)** も $O(\log N)$ で行えます。また、競プロで頻出の「値を1つだけ削除する」操作用に `erase_one(x)` を備えています。

## 計算量

重複を含む要素数を $N$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `insert(x)` / `emplace` / `erase(pos)` / `erase_one(x)` | $O(\log N)$ | 範囲版は操作要素数を $k$ として $O(k \log N)$ |
| `erase(x)` | $O((k + 1) \log N)$ | $k$ は値 `x` の重複個数（すべて削除） |
| `find` / `count` / `contains` / `lower_bound` / `upper_bound` / `equal_range` | $O(\log N)$ | `count(x)` も $O(\log N)$ |
| `get(i)` | $O(\log N)$ | 重複込みで 0-indexed $i$ 番目の要素を取得 |
| イテレータの `++` / `--` | 償却 $O(1)$ | 最悪 $O(\log N)$ |
| イテレータの `+=` / `-=` / `+` / `-` / `[]` / `<=>` | $O(\log N)$ | `+= 0`, `+= 1`, `+= -1` は定数ステップ |
| `size()` / `empty()` / `swap()` | $O(1)$ | |
| `clear()` / コンテナ同士の比較 (`==`, `<=>`) | $O(N)$ | |

- **空間計算量**: $O(N)$

## 使い方

### インクルード

```cpp
#include "ds/ordered_multiset.hpp"
```

内部で同一ディレクトリの [`ordered_set.hpp`](./ordered_set.md) をインクルードします。

### テンプレート引数

```cpp
template <typename T, typename Compare = std::less<T>>
class ordered_multiset;
```

- `T`: 格納する要素の型
- `Compare`: 比較関数オブジェクト（デフォルトは `std::less<T>`。降順にする場合は `std::greater<T>` など）

### 主なメソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `ordered_multiset()` / `(comp)` / `(first, last)` / `(init)` | コンストラクタ（初期化子リスト代入 `operator=` も対応） |
| `begin()` / `end()` / `cbegin()` / `cend()` / `rbegin()` / `rend()` / `crbegin()` / `crend()` | ランダムアクセスイテレータ・逆イテレータを返す |
| `empty()` / `size()` | 空判定・重複を含む全要素数の取得 |
| `clear()` | 全要素を削除する |
| `insert(x)` / `insert(first, last)` / `insert(init)` / `emplace(args...)` | 要素を挿入する（単一挿入・`emplace` は挿入位置の `iterator` を返す） |
| `erase(pos)` / `erase(first, last)` | イテレータ指定で1要素または範囲 `[first, last)` を削除する |
| `erase(x)` | 値 `x` と等価な要素を **すべて** 削除し、削除した個数を返す |
| `erase_one(x)` | 値 `x` と等価な要素を **1つだけ** 削除する（削除できたら `true`、存在しなければ `false`） |
| `swap(other)` | 他の `ordered_multiset` と内容を交換する |
| `count(x)` / `contains(x)` / `find(x)` | 個数取得（$O(\log N)$）・存在判定・最初の要素の検索 |
| `lower_bound(x)` / `upper_bound(x)` / `equal_range(x)` | 二分探索による位置の取得 |
| `get(i)` | 重複を含めて 0-indexed で $i$ 番目の要素への `const T&` を返す |
| `==`, `!=`, `<`, `<=`, `>`, `>=`, `<=>` | コンテナ同士の辞書順比較（C++20、内部 ID は無視して値列で比較） |

## 使用例

```cpp
#include <functional>
#include <iostream>
#include "ds/ordered_multiset.hpp"

int main() {
  ordered_multiset<int> ms = {10, 20, 20, 30, 20};
  // {10, 20, 20, 20, 30}

  // 重複個数を O(log N) で取得
  std::cout << "count(20) = " << ms.count(20) << "\n";  // 3

  // 重複を含めて 0-indexed で k 番目の要素を取得
  std::cout << "get(3) = " << ms.get(3) << "\n";  // 20
  std::cout << "get(4) = " << ms.get(4) << "\n";  // 30

  // 20 以下の要素数・20 未満の要素数をイテレータの差分で計算
  std::cout << "< 20: " << (ms.lower_bound(20) - ms.begin()) << "\n";   // 1
  std::cout << "<= 20: " << (ms.upper_bound(20) - ms.begin()) << "\n";  // 4

  // 1つだけ削除 vs 全削除
  ms.erase_one(20);  // {10, 20, 20, 30}
  std::cout << "after erase_one(20), count = " << ms.count(20) << "\n";  // 2
  ms.erase(20);  // {10, 30}
  std::cout << "after erase(20), size = " << ms.size() << "\n";  // 2

  // 降順 ordered_multiset
  ordered_multiset<int, std::greater<int>> desc = {5, 1, 5, 3};
  std::cout << "2nd largest = " << desc.get(1) << "\n";  // 5
}
```

## 注意点

- **`erase(x)` と `erase_one(x)` の違い**: `std::multiset` と同様に `erase(x)` は値 `x` に等価な要素を **すべて** 削除します。1つだけ削除したい場合は `erase_one(x)` または `erase(find(x))` を使用してください。
- **GCC / libstdc++ 専用・C++20 以上**: [`ordered_set.hpp`](./ordered_set.md) に依存するため、GCC（libstdc++）環境および **C++20 以上**が必要です。
- **重複要素が不要な場合**: 重複管理用の 64bit ID を各ノードに保持するため、重複が不要な場合は [`ordered_set.hpp`](./ordered_set.md) を使う方がメモリ効率・定数倍に優れます。
- **`get(i)` およびイテレータ演算の範囲チェック**: `get(i)` では `0 <= i < size()`、イテレータの `+=` / `-=` では移動後の位置が `0 <= idx <= size()` であることを `assert` で検査します。
- **`swap` やムーブ後のイテレータ**: 内部で `ordered_set::iterator` を保持しているため、コンテナをムーブ・破棄した後のイテレータや、`swap` を跨いだイテレータは使用しないでください。
