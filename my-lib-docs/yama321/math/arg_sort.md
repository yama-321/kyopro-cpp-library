# 整数座標の偏角ソート・偏角比較 (`yama321/math/arg_sort.hpp`)

対応ヘッダ: [`my-lib/yama321/math/arg_sort.hpp`](../../../my-lib/yama321/math/arg_sort.hpp)

## 概要

2次元平面上の整数座標点（`std::pair<long long, long long>`）に対して、浮動小数点誤差を一切出さずに偏角ソートおよび偏角比較を行う関数群です。

`+x` 軸の正方向を偏角 $0$ として反時計回り $[0, 2\pi)$ の順に並べ、外積と距離の2乗の計算に 128bit 整数 `__int128` を用いることで大きな座標でも厳密に比較できます。

## 計算量

点の個数を $N$ とします。

| 関数 | 時間計算量 | 空間計算量 |
| :--- | :--- | :--- |
| `cross` / `is_upper` / `cmp_arg` / `arg_less` / `is_same_arg` | $O(1)$ | $O(1)$ |
| `sort_by_arg(pts)` | $O(N \log N)$ | $O(\log N)$（`std::sort` のスタック領域） |

## 使い方

### インクルード

```cpp
#include "yama321/math/arg_sort.hpp"
```

### 関数一覧

点は `using P = std::pair<long long, long long>;`（`{x, y}` の順）で表します。

| 関数 | 説明 |
| :--- | :--- |
| `__int128 cross(const P& a, const P& b)` | 外積 $a \times b = a_x b_y - a_y b_x$ を返す |
| `bool is_upper(long long x, long long y)` | 点 $(x, y)$ が上半平面（ $y > 0$ または ($y = 0$ かつ $x > 0$) ）にあるか判定する |
| `bool cmp_arg(const P& a, const P& b)` | 偏角比較関数。`+x` 軸から反時計回り $[0, 2\pi)$、同偏角は原点からの距離昇順、原点 $(0, 0)$ は末尾 |
| `void sort_by_arg(std::vector<P>& pts)` | `pts` を `cmp_arg` により偏角順にソートする |
| `bool arg_less(const P& a, const P& b)` | 偏角のみを比較する関数（同偏角は同値、原点 $(0, 0)$ は末尾）。`std::lower_bound` 等に使用 |
| `bool is_same_arg(const P& a, const P& b)` | 2点が同じ偏角（同じ半直線上）にあるか判定する |

## 使用例

```cpp
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
#include "yama321/math/arg_sort.hpp"

int main() {
  using P = std::pair<long long, long long>;
  std::vector<P> pts = {{0, 0}, {2, 2}, {-1, 0}, {1, 0}, {1, 1}, {0, -1}};

  sort_by_arg(pts);
  // 結果: (1, 0), (1, 1), (2, 2), (-1, 0), (0, -1), (0, 0)
  for (auto [x, y] : pts) {
    std::cout << "(" << x << ", " << y << ") ";
  }
  std::cout << "\n";

  // 偏角ソート済み配列から (1, 1) と同じ偏角の区間を二分探索で取得
  P target = {3, 3};
  auto [l, r] = std::equal_range(pts.begin(), pts.end(), target, arg_less);
  std::cout << "same arg count = " << (r - l) << "\n";  // 2 ((1, 1) と (2, 2))

  // 同偏角判定
  std::cout << is_same_arg({1, 2}, {2, 4}) << "\n";   // 1 (true)
  std::cout << is_same_arg({1, 2}, {-1, -2}) << "\n"; // 0 (false: 反対方向)
}
```

## 注意点

- **座標の順番は `{x, y}`**: `std::pair<long long, long long>` の `first` が $x$ 座標、`second` が $y$ 座標です（[`grid.hpp`](../graph/grid.md) の `(y, x)` と逆なので注意）。
- **偏角の範囲**: `std::atan2` の $(-\pi, \pi]$ とは異なり、**`+x` 軸 $(1, 0)$ を $0$ とする反時計回り $[0, 2\pi)$** です。
- **原点 $(0, 0)$ の扱い**:
  - `cmp_arg` / `sort_by_arg` / `arg_less` のいずれでも、原点 $(0, 0)$ は他のすべての非ゼロ点より後ろ（末尾）に配置されます。
  - `is_same_arg({0, 0}, {0, 0})` は `true`、非ゼロ点との比較 `is_same_arg({0, 0}, p)` は `false` になります。
  - 尺取り法などで偏角を一周させる場合は、あらかじめ原点を取り除いておくと安全です。
- **対応環境**: GCC / Clang の 64bit 環境拡張型 `__int128` を使用しているため、32bit 環境や MSVC ではコンパイルできません（AtCoder 等の 64bit ジャッジ環境では利用可能です）。
- **オーバーフロー境界**: 外積と距離2乗は `__int128`（最大値 $\approx 1.7 \times 10^{38}$ ）で計算されるため、 $\lvert x \rvert, \lvert y \rvert \le 9 \times 10^{18}$ の範囲であればオーバーフローしません（`LLONG_MIN` 同士の二乗和のみわずかに超過するため避けてください）。
