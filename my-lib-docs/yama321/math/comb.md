# 二項係数・順列・階乗 (`yama321/math/comb.hpp`)

対応ヘッダ: [`my-lib/yama321/math/comb.hpp`](../../../my-lib/yama321/math/comb.hpp)

## 概要

二項係数 ${}_ n\mathrm{C}_ r$、順列 ${}_ n\mathrm{P}_ r$、重複組み合わせ ${}_ n\mathrm{H}_ r$、階乗 $n!$、階乗の逆元 $(n!)^{-1}$ を計算する構造体テンプレート `Comb<T>` です。

テンプレート引数 `T` に応じて自動的に計算方式を切り替えます。
- **`atcoder::modint` などの非整数型**: 階乗・逆元テーブルを必要に応じて動的拡張（lazy extend）して高速計算します。
- **`long long` などの組み込み整数型**: テーブルを持たず、`std::gcd` で約分しながら直接計算します（途中オーバーフローを極力回避）。

## 計算量

### `modint` などの非整数型の場合
これまでに要求された最大の $n$（またはコンストラクタ引数の $n$）を $M$、法を $P$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| テーブル拡張（最大 $M$ まで） | $O(M + k \log P)$ | $k$ は拡張回数（事前に `Comb<mint> comb(MAX_N)` とすれば $k = 1$） |
| `comb(n, r)` / `perm(n, r)` / `homo(n, r)` / `fact(n)` / `ifact(n)` | 償却 $O(1)$ | テーブル範囲内なら常に $O(1)$ |

- **空間計算量**: $O(M)$

### `long long` などの組み込み整数型の場合

| 操作 | 時間計算量 | 空間計算量 |
| :--- | :--- | :--- |
| `comb(n, r)` | $O(\min(r, n - r) \log \min(r, n - r))$ | $O(1)$ |
| `perm(n, r)` | $O(r)$ | $O(1)$ |
| `homo(n, r)` | $O(\min(r, n - 1) \log \min(r, n - 1))$ | $O(1)$ |
| `fact(n)` | $O(n)$ | $O(1)$ |
| `ifact(n)` | 使用不可（コンパイルエラー） | — |

## 使い方

### インクルード

```cpp
#include "yama321/math/comb.hpp"
```

### クラス宣言とメソッド一覧

```cpp
template <typename T>
struct Comb;
```

| メソッド | 説明 |
| :--- | :--- |
| `Comb(int n = 0)` | 構築する。`modint` 等の場合は `n > 0` ならサイズ `n` まで事前計算する |
| `T operator()(long long n, long long r) const` | 二項係数 ${}_ n\mathrm{C}_ r$ を返す（`r < 0` または `n < r` なら `0`） |
| `T perm(long long n, long long r) const` | 順列 ${}_ n\mathrm{P}_ r$ を返す（`r < 0` または `n < r` なら `0`） |
| `T homo(long long n, long long r) const` | 重複組み合わせ ${}_ n\mathrm{H}_ r = {}_ {n+r-1}\mathrm{C}_ r$ を返す（`n == 0 && r == 0` なら `1`、`n <= 0 \|\| r < 0` なら `0`） |
| `T fact(long long n) const` | 階乗 $n!$ を返す（要 `n >= 0`） |
| `T ifact(long long n) const` | 階乗の逆元 $(n!)^{-1}$ を返す（`modint` 等専用、要 `n >= 0`） |

## 使用例

```cpp
#include <atcoder/modint>
#include <iostream>
#include "yama321/math/comb.hpp"

int main() {
  // 1. modint での使用（動的拡張）
  using mint = atcoder::modint998244353;
  Comb<mint> comb;  // 最大値が分かるなら Comb<mint> comb(200000); とするとさらに高速
  std::cout << comb(10, 3).val() << "\n";       // 120
  std::cout << comb.perm(10, 3).val() << "\n";  // 720
  std::cout << comb.homo(10, 3).val() << "\n";  // 220 (12C3)
  std::cout << comb.fact(5).val() << "\n";      // 120
  std::cout << (comb.fact(5) * comb.ifact(5)).val() << "\n";  // 1

  // 2. long long での使用（mod なし）
  Comb<long long> comb_ll;
  std::cout << comb_ll(60, 30) << "\n";         // 118264581564861424
}
```

## 注意点

- **`modint` 使用時の制約**:
  - 法は素数であり、かつ $n < \text{MOD}$ である必要があります（ $n \ge \text{MOD}$ だと $n! \equiv 0 \pmod{\text{MOD}}$ となり、`T(1) / _fact[n]` でゼロ除算／アサート失敗になります）。
  - 内部でサイズ `n + 1` の配列を確保するため、 $n = 10^9$ のような巨大な値を渡すと MLE / TLE になります。
  - $n$ が少しずつ増加する順（例: $n = 1, 2, \dots, N$ ）に毎回拡張すると `T(1) / _fact[n]` が多数回呼ばれる可能性があるため、最大 $N$ が分かっている場合は `Comb<mint> comb(N);` で事前確保しておくことを推奨します。
- **整数型使用時のオーバーフロー**:
  - `comb_ll(n, r)` は `std::gcd` で約分するため最終結果が `long long` に収まる範囲（例: ${}_ {60}\mathrm{C}_ {30}$ ）までは安全に計算できますが、答え自体が `LLONG_MAX` を超える場合はオーバーフローします。
  - `fact` や `perm` も同様に、`long long` では $21!$ 以上でオーバーフローします。
  - `ifact` を組み込み整数型で呼ぶと `static_assert` によりコンパイルエラーになります。
- **`fact` / `ifact` の負数引数**: `n < 0` を渡すと `assert(n >= 0)` で異常終了します（一方 `operator()`, `perm`, `homo` は範囲外に対して安全に `0` を返します）。
- **特殊型 `__int128` を使う場合**: コンパイラのモード（`-std=c++20` と `-std=gnu++20`）によって `std::is_integral_v<__int128>` の真偽が変わる場合があるため、整数計算には通常の `long long` を使うのが確実です。
