# デバッグ出力ユーティリティ (`debug.hpp`)

対応ヘッダ: [`my-lib/debug.hpp`](../my-lib/debug.hpp)

## 概要

ローカルでのデバッグ時に、変数名と値を標準エラー出力 (`std::cerr`) へ見やすく出力するための `debug(...)` マクロと、標準コンテナ (`pair`, `tuple`, `vector`, `set`, `map`) 用の `operator<<` オーバーロードを提供します。

マクロ `_GLIBCXX_DEBUG` が定義されているときのみ有効になり、未定義時（ジャッジ提出時など）には何もしない式 `((void)0)` に展開されます。

## 計算量

- **`_GLIBCXX_DEBUG` 未定義時**: 時間・空間計算量ともに $O(1)$（完全に無視され、オーバーヘッドなし）。
- **`_GLIBCXX_DEBUG` 定義時**: 出力するコンテナ・変数の全要素数の合計を $S$ として、時間 $O(S)$、空間 $O(1)$（ネストの深さに比例する再帰スタックを除く）。

## 使い方

### インクルードとコンパイルオプション

```cpp
#include "debug.hpp"
```

デバッグ出力を有効にするには、コンパイル時に `-D_GLIBCXX_DEBUG` を付与します。

```bash
g++ -std=c++23 -D_GLIBCXX_DEBUG main.cpp
```

### 提供される機能

#### `debug(...)` マクロ
1つ以上の任意の引数を渡し、変数名（式文字列）と値を `std::cerr` に出力します。`std::boolalpha` が適用されるため、`bool` 型は `true` / `false` として表示されます。

```cpp
debug(x);
debug(a, b, v);
```

#### 対応コンテナと出力フォーマット
前方宣言されているため、`vector<pair<int, set<int>>>` のようなネストしたコンテナも再帰的に出力できます。

| 型 | 出力例 |
| :--- | :--- |
| `std::pair<T, U>` | `(1, 2)` |
| `std::tuple<Args...>` | `(1, abc, true)` |
| `std::vector<T>` | `[1 2 3]` |
| `std::set<T>` | `{1 2 3}` |
| `std::map<K, V>` | `{a: 1 b: 2}` |

## 使用例

```cpp
#include <bits/stdc++.h>
#include "debug.hpp"
using namespace std;

int main() {
  int x = 42;
  bool ok = true;
  vector<int> v = {1, 2, 3};
  map<string, pair<int, int>> mp = {{"A", {1, 2}}, {"B", {3, 4}}};
  tuple<int, string, vector<int>> t = {7, "hi", {10, 20}};

  debug(x, ok);
  // [x, ok]: 42 true
  debug(v);
  // [v]: [1 2 3]
  debug(mp);
  // [mp]: {A: (1, 2) B: (3, 4)}
  debug(t);
  // [t]: (7, hi, [10 20])
}
```

## 注意点

- **有効化条件**: `_GLIBCXX_DEBUG` の定義に連動しています。AtCoder などのオンラインジャッジでは通常未定義のため、提出コードに `debug(...)` を残したままでも実行時間・標準出力に影響しません。
- **副作用のある式を渡さないこと**: `_GLIBCXX_DEBUG` が未定義の環境では `debug(...)` の引数は評価されません。`debug(v.back(), ++cnt)` のような副作用を含む式を書くと、デバッグ時と本番時で挙動が変わります。
- **`operator<<` を通常の出力に使わないこと**: `vector` や `pair` などの `operator<<` は `#ifdef _GLIBCXX_DEBUG` の内側でのみ定義されています。`std::cout << v;` のように本番コード側で利用すると提出時にコンパイルエラーになります。
- **未対応コンテナ**: `std::array`, `std::deque`, `std::multiset`, `std::unordered_map`, `std::queue` などはオーバーロードされていないため直接渡せません。また `atcoder::modint` を出力する場合は `x.val()` に変換してください。
- **`std::cerr` のフラグ変更**: `debug(...)` 実行時に `std::cerr << std::boolalpha;` を設定するため、以降の `std::cerr` への `bool` 出力も `true` / `false` 表示になります。
- **C++ バージョン**: 畳み込み式・`std::apply`・`if constexpr` を使用しているため **C++17 以上**が必要です。
