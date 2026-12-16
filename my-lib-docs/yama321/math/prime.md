# 単発の整数論関数：素数判定・約数列挙・素因数分解 (`yama321/math/prime.hpp`)

対応ヘッダ: [`my-lib/yama321/math/prime.hpp`](../../../my-lib/yama321/math/prime.hpp)

## 概要

単一の整数 $n$ に対して、試し割り法で以下の整数論処理を行う関数群です。

- 素数判定 (`is_prime`)
- 約数の昇順全列挙 (`divisors`)
- 素因数分解 (`factorize`)

前計算なしでそのまま呼び出せるため、 $n \le 10^{12} \sim 10^{14}$ 程度の単発クエリに適しています。

## 計算量

| 関数 | 時間計算量 | 空間計算量 | 備考 |
| :--- | :--- | :--- | :--- |
| `is_prime(n)` | $O(\sqrt{n})$ | $O(1)$ | |
| `divisors(n)` | $O(\sqrt{n})$ | $O(d(n))$ | $d(n)$ は $n$ の約数の個数 |
| `factorize(n)` | $O(\sqrt{n})$ | $O(\omega(n))$ | $\omega(n) = O(\log n / \log \log n)$ は異なる素因数の個数 |

## 使い方

### インクルード

```cpp
#include "yama321/math/prime.hpp"
```

### 関数一覧

| 関数 | 説明 |
| :--- | :--- |
| `bool is_prime(long long n)` | $n$ が素数なら `true`、そうでなければ `false` を返す（ $n < 2$ は `false`） |
| `std::vector<long long> divisors(long long n)` | 正整数 $n$ の正の約数をすべて昇順で返す |
| `std::vector<std::pair<long long, int>> factorize(long long n)` | 正整数 $n$ を素因数分解し、`{素因数, 指数}` のペアを素因数の昇順で返す |

## 使用例

```cpp
#include <iostream>
#include "yama321/math/prime.hpp"

int main() {
  // 素数判定
  std::cout << is_prime(17) << "\n";  // 1 (true)
  std::cout << is_prime(1) << "\n";   // 0 (false)

  // 約数全列挙（昇順）
  auto divs = divisors(36);  // {1, 2, 3, 4, 6, 9, 12, 18, 36}
  for (long long d : divs) std::cout << d << " ";
  std::cout << "\n";

  // 素因数分解
  auto pf = factorize(360);  // {{2, 3}, {3, 2}, {5, 1}} (360 = 2^3 * 3^2 * 5^1)
  for (auto [p, e] : pf) {
    std::cout << p << "^" << e << " ";
  }
  std::cout << "\n";
}
```

## 注意点

- **オーバーフロー対策**: ループ条件に `i * i <= n` ではなく `i <= n / i` を用いているため、`long long` 最大値付近の $n$ でもループ変数がオーバーフローしません。
- **非正数・ $n = 1$ の挙動**:
  - `is_prime(n)` は $n \le 1$（負数・0・1）に対して `false` を返します。
  - `divisors(n)` は $n \ge 1$ を想定しています。 $n \le 0$ を渡すと空の `vector` を返します。
  - `factorize(1)` は素因数を持たないため空の `vector` を返します。 $n \le 0$ でも空の `vector` を返します。
- **計算量の上限と使い分け**:
  - 単発呼び出しの実用上限は $n \le 10^{14}$ 程度です（ $n \approx 10^{18}$ では $\sqrt{n} \approx 10^9$ となり TLE します。その場合は Miller-Rabin 素数判定や Pollard's rho 法が必要です）。
  - $N \le 10^6$ 以下の多数の値に対して素数判定を行いたい場合は、[`sieve.hpp`](./sieve.md) を使用してください。
