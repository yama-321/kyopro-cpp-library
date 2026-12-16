# 座標圧縮 (`yama321/ds/coord_compress.hpp`)

対応ヘッダ: [`my-lib/yama321/ds/coord_compress.hpp`](../../../my-lib/yama321/ds/coord_compress.hpp)

## 概要

任意の比較可能な値の集合に対して座標圧縮を行い、値の昇順に `0`-indexed の連番 ID（`0, 1, ..., size() - 1`）を割り当てるクラステンプレートです。

値から ID への変換（`id` / `operator()`）と ID から元の値への逆変換（`val` / `operator[]`）の両方をサポートしており、初回クエリ時に自動でソート・重複削除を行う遅延初期化方式を採用しています。

## 計算量

追加された値の総数を $N$、重複削除後の要素数を $M$（ $M \le N$ ）とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| コンストラクタ | $O(N)$（引数なしなら $O(1)$） | `vector` をムーブで受け取れば $O(1)$ |
| `add(x)` | 償却 $O(1)$ | `initialized` を `false` に戻す |
| `init()` | $O(N \log N)$ | 初期化済みなら $O(1)$ |
| `id(x)` / `operator()(x)` | $O(\log M)$ | 未初期化時は先に `init()` を実行 |
| `contains(x)` | $O(\log M)$ | 未初期化時は先に `init()` を実行 |
| `val(i)` / `operator[](i)` | $O(1)$ | 未初期化時は先に `init()` を実行 |
| `size()` / `values()` | $O(1)$ | 未初期化時は先に `init()` を実行 |

- **空間計算量**: $O(N)$

## 使い方

### インクルード

```cpp
#include "yama321/ds/coord_compress.hpp"
```

### クラス宣言

```cpp
template <typename T = long long>
class coord_compress;
```

### メソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `coord_compress()` | 空の状態で構築する |
| `explicit coord_compress(std::vector<T> xs)` | 配列 `xs` を初期要素として構築する |
| `void add(const T& x)` | 値 `x` を追加する |
| `void init()` | 内部配列をソートして重複を削除する（未呼び出しでも他メソッド実行時に自動で呼ばれる） |
| `int id(const T& x)` / `int operator()(const T& x)` | `x` 以上の最小要素の位置（`0`-indexed の圧縮後 ID）を返す |
| `const T& val(int i)` / `const T& operator[](int i)` | ID `i` に対応する元の値を返す |
| `bool contains(const T& x)` | 値 `x` が登録されているか判定する |
| `int size()` | 圧縮後（重複削除後）の要素数を返す |
| `const std::vector<T>& values()` | 圧縮後のソート済み配列への定数参照を返す |

## 使用例

```cpp
#include <iostream>
#include <vector>
#include "yama321/ds/coord_compress.hpp"

int main() {
  std::vector<long long> a = {100, 5, 100, 30};
  coord_compress<long long> cc(a);
  cc.add(10);
  // 圧縮後の配列: {5, 10, 30, 100}

  // init() は省略しても自動で呼ばれる（明示的に呼んでもよい）
  std::cout << "size = " << cc.size() << "\n";        // 4
  std::cout << "id(30) = " << cc.id(30) << "\n";      // 2
  std::cout << "cc(100) = " << cc(100) << "\n";       // 3
  std::cout << "val(1) = " << cc.val(1) << "\n";      // 10
  std::cout << "cc[2] = " << cc[2] << "\n";           // 30
  std::cout << "has 20? " << cc.contains(20) << "\n"; // 0 (false)
  std::cout << "id(20) = " << cc.id(20) << "\n";      // 2 (20 以上で最小の 30 の位置)
}
```

## 注意点

- **`add()` と参照メソッドを交互に呼ばないこと**: `add()` を呼ぶたびに未初期化状態に戻るため、`add()` と `id()` を交互に繰り返すと毎回 $O(N \log N)$ のソートが走り TLE になります。必ずすべての要素を `add()` し終えてから参照メソッドを使ってください。
- **未登録の値に対する `id(x)` の挙動**: 内部で `std::lower_bound` を使っているため、未登録の `x` を渡した場合は **`x` 以上の最小要素のインデックス**（すべての登録値より大きければ `size()`）を返します。完全一致の有無を調べたい場合は `contains(x)` を併用してください。
- **範囲外アクセス**: `val(i)` / `operator[](i)` は範囲チェックを行いません。必ず `0 <= i < size()` の範囲でアクセスしてください。
- **`const` オブジェクトでは参照メソッドを呼べない**: `id()`, `val()`, `contains()`, `size()`, `values()` は遅延 `init()` を呼ぶ設計のため非 `const` メソッドです。関数に引数として渡す際は `const coord_compress<T>&` ではなく非 `const` 参照 `coord_compress<T>&` を使用してください。
- **要素型 `T` の要件**: `std::sort` と `std::unique` を使うため、`<` 演算子と `==` 演算子が必要です。
