# 二項係数・順列・階乗 (`math/comb.hpp`)

対応ヘッダ: [`my-lib/math/comb.hpp`](../../my-lib/math/comb.hpp)

## 概要

二項係数 ${}_ n\mathrm{C}_ r$、順列 ${}_ n\mathrm{P}_ r$、重複組み合わせ ${}_ n\mathrm{H}_ r$、階乗 $n!$、階乗の逆元 $(n!)^{-1}$ を計算するライブラリです。

`comb_init(型名);`（または事前確保サイズ付きの `comb_init(型名, N);`）と宣言するだけで、`comb(n, r)`, `perm(n, r)`, `homo(n, r)`, `fact(n)`, `ifact(n)` を関数のようにそのまま呼び出せます。複数の型を同時に使いたい場合は内部の構造体テンプレート `Comb<T>` を直接宣言することもできます。

指定した型 `T` に応じて自動的に計算方式を切り替えます。
- **`atcoder::modint` などの非整数型**: 階乗・逆元テーブルを必要に応じて動的拡張（lazy extend）して高速計算します。動的 `modint` で `set_mod` により法が変わった場合も自動でテーブルをリセットします。
- **`long long` などの組み込み整数型**: テーブルを持たず、`std::gcd` で約分しながら直接計算します（途中オーバーフローを極力回避）。

## 計算量

### `modint` などの非整数型の場合
これまでに要求された最大の $n$（または初期確保サイズの $n$）を $M$、法を $P$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| テーブル拡張（最大 $M$ まで） | $O(M + k \log P)$ | $k$ は拡張回数（事前に `comb_init(mint, MAX_N);` とすれば $k = 1$） |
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
#include "math/comb.hpp"
```

### 初期化と関数一覧（`comb_init`）

グローバルスコープ・関数内スコープのどちらでも宣言できます。

```cpp
comb_init(mint998);          // 動的拡張（初期サイズ 0）
comb_init(mint998, 200000);  // サイズ 200000 まで事前確保
comb_init(long long);        // mod なしの整数型
```

| 呼び出し | 説明 |
| :--- | :--- |
| `comb(n, r)` | 二項係数 ${}_ n\mathrm{C}_ r$ を返す（`r < 0` または `n < r` なら `0`） |
| `perm(n, r)` | 順列 ${}_ n\mathrm{P}_ r$ を返す（`r < 0` または `n < r` なら `0`） |
| `homo(n, r)` | 重複組み合わせ ${}_ n\mathrm{H}_ r = {}_ {n+r-1}\mathrm{C}_ r$ を返す（`n == 0 && r == 0` なら `1`、`n <= 0 \|\| r < 0` なら `0`） |
| `fact(n)` | 階乗 $n!$ を返す（要 `n >= 0`） |
| `ifact(n)` | 階乗の逆元 $(n!)^{-1}$ を返す（`modint` 等専用、要 `n >= 0`） |

### 複数の型を同時に使いたい場合（`Comb<T>` 直接利用）

同一スコープで `comb_init` は1回までですが、`Comb<T>` 構造体を直接宣言すれば複数インスタンスを併用できます（`c(n, r)`, `c.perm(n, r)`, `c.homo(n, r)`, `c.fact(n)`, `c.ifact(n)`）。

## 使用例

```cpp
#include <atcoder/modint>
#include <iostream>
#include "math/comb.hpp"

using mint = atcoder::modint998244353;

// グローバルスコープでの初期化も可能
comb_init(mint);  // 最大値が分かるなら comb_init(mint, 200000);

int main() {
  // 1. modint での使用
  std::cout << comb(10, 3).val() << "\n";       // 120
  std::cout << perm(10, 3).val() << "\n";       // 720
  std::cout << homo(10, 3).val() << "\n";       // 220 (12C3)
  std::cout << fact(5).val() << "\n";           // 120
  std::cout << (fact(5) * ifact(5)).val() << "\n";  // 1

  // 2. 関数内スコープでの初期化（long long、mod なし）
  {
    comb_init(long long);
    std::cout << comb(60, 30) << "\n";          // 118264581564861424
  }
}
```

## 注意点

- **同一スコープでの `comb_init` の重複呼び出し不可**: `comb_init` はそのスコープ内に `comb`, `perm`, `homo`, `fact`, `ifact` を定義するため、同じスコープ内で2回以上呼ぶと変数名の再定義エラーになります。複数種類を同時に使いたい場合は `Comb<T>` を直接宣言してください。
- **コンマを含むテンプレート型名**: マクロ引数の仕様上、`comb_init(Foo<A, B>);` のようにコンマを含む型名はそのまま渡せません。事前に `using MyType = Foo<A, B>;` と別名を付けてから `comb_init(MyType);` としてください。
- **`modint` 使用時の制約**:
  - 法は素数であり、かつ $n < \text{MOD}$ である必要があります（ $n \ge \text{MOD}$ だと $n! \equiv 0 \pmod{\text{MOD}}$ となり、`T(1) / _fact[n]` でゼロ除算／アサート失敗になります）。
  - 内部でサイズ `n + 1` の配列を確保するため、 $n = 10^9$ のような巨大な値を渡すと MLE / TLE になります。
  - $n$ が少しずつ増加する順（例: $n = 1, 2, \dots, N$ ）に毎回拡張すると `T(1) / _fact[n]` が多数回呼ばれる可能性があるため、最大 $N$ が分かっている場合は `comb_init(mint, N);` で事前確保しておくことを推奨します。
- **整数型使用時のオーバーフロー**:
  - `comb(n, r)` は `std::gcd` で約分するため最終結果が `long long` に収まる範囲（例: ${}_ {60}\mathrm{C}_ {30}$ ）までは安全に計算できますが、答え自体が `LLONG_MAX` を超える場合はオーバーフローします。
  - `fact` や `perm` も同様に、`long long` では $21!$ 以上でオーバーフローします。
  - `ifact` を組み込み整数型で呼ぶと `static_assert` によりコンパイルエラーになります（呼ばなければコンパイルは通ります）。
- **`fact` / `ifact` の負数引数**: `n < 0` を渡すと `assert(n >= 0)` で異常終了します（一方 `comb`, `perm`, `homo` は範囲外に対して安全に `0` を返します）。
- **特殊型 `__int128` を使う場合**: コンパイラのモード（`-std=c++20` と `-std=gnu++20`）によって `std::is_integral_v<__int128>` の真偽が変わる場合があるため、整数計算には通常の `long long` を使うのが確実です。
