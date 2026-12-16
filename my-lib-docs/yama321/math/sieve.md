# エラトステネスの篩 (`yama321/math/sieve.hpp`)

対応ヘッダ: [`my-lib/yama321/math/sieve.hpp`](../../../my-lib/yama321/math/sieve.hpp)

## 概要

エラトステネスの篩（Sieve of Eratosthenes）により、指定した上限 $n$ 以下のすべての整数に対する素数判定テーブル（`std::vector<bool>`）および素数一覧（`std::vector<int>`）を構築する関数群です。

## 計算量

| 関数 | 時間計算量 | 空間計算量 | 備考 |
| :--- | :--- | :--- | :--- |
| `sieve(n)` | $O(n \log \log n)$ | $O(n)$ ビット（約 $n / 8$ バイト） | `std::vector<bool>` のビット圧縮による |
| `get_primes(n)` | $O(n \log \log n)$ | $O(n / \log n)$ 要素 + 作業領域 $O(n)$ ビット | 素数定理より $n$ 以下の素数は約 $n / \ln n$ 個 |

## 使い方

### インクルード

```cpp
#include "yama321/math/sieve.hpp"
```

### 関数一覧

| 関数 | 説明 |
| :--- | :--- |
| `std::vector<bool> sieve(int n)` | 長さ `n + 1` のテーブルを返す。`is_p[x]` は $x$ が素数なら `true`、そうでなければ `false`（ $0 \le x \le n$ ） |
| `std::vector<int> get_primes(int n)` | $n$ 以下のすべての素数を昇順に格納した `std::vector<int>` を返す |

## 使用例

```cpp
#include <iostream>
#include "yama321/math/sieve.hpp"

int main() {
  int N = 30;

  // 0..N の素数判定テーブルを作成
  auto is_p = sieve(N);
  std::cout << "is 17 prime? " << is_p[17] << "\n";  // 1 (true)
  std::cout << "is 21 prime? " << is_p[21] << "\n";  // 0 (false)

  // N 以下の素数一覧を取得
  auto primes = get_primes(N);
  // {2, 3, 5, 7, 11, 13, 17, 19, 23, 29}
  for (int p : primes) {
    std::cout << p << " ";
  }
  std::cout << "\n";
}
```

## 注意点

- **引数の範囲**: `n >= 0` を渡してください（負数を渡すと `vector` のサイズ指定が不正になり未定義動作となります）。`n = 0` や `n = 1` の場合、`sieve(n)` はすべて `false`、`get_primes(n)` は空配列を返します。
- **`n` の上限とオーバーフロー**:
  - 内部ループ `for (int j = i * i; j <= n; j += i)` で `j` は 32bit `int` を使うため、`n` が `INT_MAX`（約 $2.1 \times 10^9$）に近いと `j += i` がオーバーフローする恐れがあります。
  - 競技プログラミングにおける時間・メモリ制約上の実用的な上限は $n \le 10^7 \sim 10^8$ 程度です。
- **`std::vector<bool>` の特性**: `sieve(n)` の戻り値はビット圧縮された `std::vector<bool>` です。省メモリな反面、`bool& r = is_p[i];` のような通常の参照は取れない点に注意してください（値コピー `bool f = is_p[i];` は問題ありません）。
- **単発の大きな値への使い分け**: $n = 10^{12}$ のような大きな数1つだけ素数判定したい場合は篩ではなく [`prime.hpp`](./prime.md) の `is_prime` を使用してください。
