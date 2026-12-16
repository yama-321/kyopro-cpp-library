# 拡張ユークリッドの互除法 (`yama321/math/ext_gcd.hpp`)

対応ヘッダ: [`my-lib/yama321/math/ext_gcd.hpp`](../../../my-lib/yama321/math/ext_gcd.hpp)

## 概要

整数 $a, b$ に対して一次不定方程式

$$
ax + by = \gcd(a, b)
$$

を満たす整数解 $(x, y)$ の1つを求め、同時に $\gcd(a, b)$ を返す拡張ユークリッドの互除法です。

法 $m$ が素数でない場合のモジュラ逆元（ $\gcd(a, m) = 1$ のとき $ax \equiv 1 \pmod m$ ）や、一般の一次不定方程式 $ax + by = c$ の特殊解を求める際に利用します。

## 計算量

| 項目 | 計算量 |
| :--- | :--- |
| 時間計算量 | $O(\log \min(\lvert a \rvert, \lvert b \rvert))$ |
| 空間計算量 | $O(\log \min(\lvert a \rvert, \lvert b \rvert))$（再帰呼び出しのスタック領域） |

## 使い方

### インクルード

```cpp
#include "yama321/math/ext_gcd.hpp"
```

### 関数シグネチャ

```cpp
inline long long ext_gcd(long long a, long long b, long long& x, long long& y);
```

- **引数**
  - `a`, `b`: 対象の2整数
  - `x`, `y`: 解 $(x, y)$ を受け取る参照変数（呼び出し前の初期値は不要）
- **戻り値**
  - $g = \gcd(a, b)$（ $ax + by = g$ を満たす）

## 使用例

```cpp
#include <iostream>
#include "yama321/math/ext_gcd.hpp"

int main() {
  // 1. ax + by = gcd(a, b) を解く
  long long a = 111, b = 30;
  long long x, y;
  long long g = ext_gcd(a, b, x, y);
  // g = 3, 111 * 3 + 30 * (-11) = 3
  std::cout << "gcd=" << g << ", x=" << x << ", y=" << y << "\n";

  // 2. 合成数 mod m に対する逆元を求める (gcd(v, m) == 1 のとき)
  long long v = 7, m = 12;
  long long inv, dummy;
  if (ext_gcd(v, m, inv, dummy) == 1) {
    inv = (inv % m + m) % m;  // [0, m) に正規化
    std::cout << "7^(-1) mod 12 = " << inv << "\n";  // 7 (7 * 7 = 49 ≡ 1 mod 12)
  }
}
```

## 注意点

- **負の引数を与えた場合**: $a < 0$ または $b < 0$ の場合、戻り値 `g` が負になることがあります（ $ax + by = g$ かつ $\lvert g \rvert = \gcd(\lvert a \rvert, \lvert b \rvert)$ は成り立ちます）。非負の $\gcd$ が必要な場合は、事前に正にするか、`if (g < 0) { g = -g; x = -x; y = -y; }` と符号を反転してください。
- **解 `x`, `y` の符号と正規化**: 返される `x`, `y` は負になることがあります。モジュラ逆元として使う場合は必ず `(x % m + m) % m` のように $[0, m)$ に正規化してください。
- **`a == 0 && b == 0` の場合**: `g = 0, x = 1, y = 0` が返ります。
- **一次不定方程式 $ax + by = c$ への応用**: $c$ が $g$ の倍数でない場合は整数解が存在しません。倍数であるときは、得られた解に $c / g$ を掛ける際（`x * (c / g)`）の `long long` オーバーフローに注意してください。
