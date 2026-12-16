# ランレングス圧縮 / RLE (`yama321/algo/rle.hpp`)

対応ヘッダ: [`my-lib/yama321/algo/rle.hpp`](../../../my-lib/yama321/algo/rle.hpp)

## 概要

配列や文字列などのコンテナに対してランレングス圧縮（Run-Length Encoding）を行い、隣接する同一要素を `{値, 連続する個数}` のペアの配列に変換して返す関数テンプレートです。

## 計算量

要素数を $N$、圧縮後のブロック数（ラン数）を $K$（ $K \le N$ ）とします。

| 項目 | 計算量 |
| :--- | :--- |
| 時間計算量 | $O(N)$ |
| 空間計算量 | $O(K)$（最悪 $O(N)$） |

## 使い方

### インクルード

```cpp
#include "yama321/algo/rle.hpp"
```

### 関数シグネチャ

```cpp
template <typename Container>
std::vector<std::pair<typename Container::value_type, long long>> rle_build(
    const Container& a);
```

- **引数**
  - `a`: 圧縮対象のコンテナ（`std::vector`, `std::string`, `std::string_view`, `std::array` など、`value_type` と範囲 for 文に対応するもの）
- **戻り値**
  - `{値, 個数}`（`std::pair<T, long long>`）の `std::vector`。
  - 空のコンテナが渡された場合は空の `std::vector` を返します。

## 使用例

```cpp
#include <iostream>
#include <string>
#include <vector>
#include "yama321/algo/rle.hpp"

int main() {
  std::vector<int> a = {1, 1, 2, 2, 2, 1};
  auto rle = rle_build(a);  // {{1, 2}, {2, 3}, {1, 1}}
  for (auto [val, cnt] : rle) {
    std::cout << val << " x " << cnt << "\n";
  }

  std::string s = "aaabbc";
  auto rle_s = rle_build(s);  // {{'a', 3}, {'b', 2}, {'c', 1}}
  for (auto [ch, cnt] : rle_s) {
    std::cout << ch << ":" << cnt << " ";
  }
  std::cout << "\n";
}
```

## 注意点

- **文字列リテラルを直接渡さないこと**: テンプレート内で `typename Container::value_type` を参照しているため、`rle_build("aaabb")` はコンパイルエラーになります。`rle_build(std::string("aaabb"))` または `rle_build(std::string_view("aaabb"))` のように渡してください。
- **要素型の要件**: 要素型 `T` は等値比較演算子 `==` をサポートしている必要があります。
- **個数の型**: 連続する個数はオーバーフローを避けるため `long long` になっています。
- **空入力の扱い**: 空の配列・空文字列を渡した場合は要素数 0 の空 `vector` が返ります。`rle.front()` や `rle.back()` にアクセスする前に `.empty()` を確認してください。
