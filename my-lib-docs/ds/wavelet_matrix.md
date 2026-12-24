# Wavelet Matrix (`ds/wavelet_matrix.hpp`)

対応ヘッダ: [`my-lib/ds/wavelet_matrix.hpp`](../../my-lib/ds/wavelet_matrix.hpp)

## 概要

静的配列に対して、任意の半開区間 $[l, r)$ における **$k$ 番目に小さい・大きい値の取得 (`kth_smallest` / `kth_largest`)**、**指定値の出現回数 (`rank`)**、**値域内の個数カウント (`range_freq`)**、**指定値未満の最大値・指定値以上の最小値 (`prev_value` / `next_value`)** を高速に処理するデータ構造です。

内部に座標圧縮（`std::vector<T>` のソート・重複削除）を内蔵しているため、負の数や $10^{18}$ クラスの値（`LLONG_MIN` / `LLONG_MAX` を含む）を持つ任意の順序付き型を前処理なしでそのまま扱えます。また、`prev_value` / `next_value` で該当する値が存在しない場合は番兵値ではなく `std::optional<T>`（`std::nullopt`）で安全に返します。

## 計算量

配列の長さを $N$、配列に含まれる相異なる値の種類数を $\sigma$（ $\sigma \le N$ ）とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `wavelet_matrix(a)`（構築） | $O(N \log N)$ | 座標圧縮のソート + $\lceil \log_2 \sigma \rceil$ 層のビットベクトル構築 |
| `access(i)` / `operator[](i)` | $O(\log \sigma)$ | |
| `rank(l, r, x)` / `rank(r, x)` | $O(\log \sigma)$ | |
| `kth_smallest(l, r, k)` / `kth_largest(l, r, k)` | $O(\log \sigma)$ | |
| `range_freq(l, r, upper)` / `range_freq(l, r, lower, upper)` | $O(\log \sigma)$ | |
| `prev_value(l, r, upper)` / `next_value(l, r, lower)` | $O(\log \sigma)$ | |
| `size()` / `empty()` | $O(1)$ | |

- **空間計算量**: $O(N \log \sigma)$ ビット + $O(\sigma)$ ワード（座標圧縮配列）

## 使い方

### インクルード

```cpp
#include "ds/wavelet_matrix.hpp"
```

### テンプレート引数

```cpp
template <typename T = long long>
class wavelet_matrix;
```

- `T`: 格納する要素の型（デフォルトは `long long`）

### メソッド一覧

区間はすべて **0-indexed の半開区間 $[l, r)$**、$k$ 番目指定も **0-indexed** です。

| メソッド | 説明 |
| :--- | :--- |
| `wavelet_matrix()` | 空の Wavelet Matrix を構築する |
| `explicit wavelet_matrix(const std::vector<T>& a)` | 配列 `a` から構築する（空配列も可） |
| `long long size() const` | 要素数 $N$ を返す |
| `bool empty() const` | 空配列か判定する |
| `T access(long long i) const` / `T operator[](long long i) const` | 0-indexed で `i` 番目の要素を返す（要 $0 \le i < N$ ） |
| `long long rank(long long l, long long r, const T& x) const` | $[l, r)$ に含まれる値 `x` の個数を返す（ $l \ge r$ なら `0`） |
| `long long rank(long long r, const T& x) const` | 先頭区間 $[0, r)$ に含まれる値 `x` の個数を返す |
| `T kth_smallest(long long l, long long r, long long k) const` | $[l, r)$ で `k` 番目（0-indexed）に小さい値を返す（要 $0 \le l < r \le N,\ 0 \le k < r - l$ ） |
| `T kth_largest(long long l, long long r, long long k) const` | $[l, r)$ で `k` 番目（0-indexed）に大きい値を返す（要 $0 \le l < r \le N,\ 0 \le k < r - l$ ） |
| `long long range_freq(long long l, long long r, const T& upper) const` | $[l, r)$ に含まれる `upper` **未満**（ $< \text{upper}$ ）の要素数を返す |
| `long long range_freq(long long l, long long r, const T& lower, const T& upper) const` | $[l, r)$ に含まれる半開区間 $[\text{lower}, \text{upper})$（ $\text{lower} \le x < \text{upper}$ ）の要素数を返す |
| `std::optional<T> prev_value(long long l, long long r, const T& upper) const` | $[l, r)$ に含まれる `upper` **未満**（ $< \text{upper}$ ）で最大の値を返す（該当なしなら `std::nullopt`） |
| `std::optional<T> next_value(long long l, long long r, const T& lower) const` | $[l, r)$ に含まれる `lower` **以上**（ $\ge \text{lower}$ ）で最小の値を返す（該当なしなら `std::nullopt`） |

## 使用例

```cpp
#include <iostream>
#include <vector>
#include "ds/wavelet_matrix.hpp"

int main() {
  std::vector<long long> a = {5, -2, 1000000000000000000LL, 5, 1, -100};
  wavelet_matrix<long long> wm(a);

  // ランダムアクセス
  std::cout << "a[2] = " << wm.access(2) << "\n";  // 1000000000000000000

  // [0, 5) における 5 の個数
  std::cout << "rank(0, 5, 5) = " << wm.rank(0, 5, 5) << "\n";  // 2

  // [0, 6) で 0-indexed の 1 番目に小さい値・0 番目に大きい値
  std::cout << "2nd smallest = " << wm.kth_smallest(0, 6, 1) << "\n";  // -2
  std::cout << "largest = " << wm.kth_largest(0, 6, 0) << "\n";  // 1000000000000000000

  // [0, 6) で -10 <= x < 6 を満たす個数
  std::cout << "range_freq = " << wm.range_freq(0, 6, -10, 6) << "\n";  // 4 ({5, -2, 5, 1})

  // [0, 6) で 5 未満の最大値 / 6 以上の最小値
  if (auto pv = wm.prev_value(0, 6, 5)) {
    std::cout << "prev(< 5) = " << *pv << "\n";  // 1
  }
  if (auto nv = wm.next_value(0, 6, 6)) {
    std::cout << "next(>= 6) = " << *nv << "\n";  // 1000000000000000000
  }
  if (!wm.prev_value(0, 6, -100)) {
    std::cout << "no value < -100\n";
  }
}
```

## 注意点

- **静的データ構造**: 構築後の要素変更（更新・挿入・削除）には対応していません。
- **`range_freq` の値域は半開区間 $[\text{lower}, \text{upper})$**: 閉区間 $[a, b]$ に含まれる個数を求めたい場合は、オーバーフローしない範囲で `wm.range_freq(l, r, a, b + 1)` とするか、`b` が型の最大値になり得る場合は `wm.range_freq(l, r, b) + wm.rank(l, r, b) - wm.range_freq(l, r, a)` を使用してください。
- **`prev_value` と `next_value` の不等号**:
  - `prev_value(l, r, upper)` は **厳密に未満**（ $x < \text{upper}$ ）の最大値です（ $x \le \text{upper}$ の最大値が欲しい場合は `upper + 1` を渡すか、`rank(l, r, upper) > 0` を確認してください）。
  - `next_value(l, r, lower)` は **以上**（ $x \ge \text{lower}$ ）の最小値です（`std::lower_bound` と同じ仕様）。
- **空区間 ($l \ge r$) の挙動**:
  - `rank`, `range_freq` は `0` を返します。
  - `prev_value`, `next_value` は `std::nullopt` を返します。
  - `kth_smallest`, `kth_largest` は $0 \le l < r \le N$ および $0 \le k < r - l$ を `assert` で要求します。
- **C++ バージョン**: `<bit>`（`std::popcount`, `std::bit_width`）を使用しているため **C++20 以上**が必要です。
