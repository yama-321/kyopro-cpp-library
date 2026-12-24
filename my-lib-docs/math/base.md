# 任意桁数の進数変換 (`math/base.hpp`)

対応ヘッダ: [`my-lib/math/base.hpp`](../../my-lib/math/base.hpp)

## 概要

2進数〜36進数の範囲で、 **任意桁数（多倍長）** の整数文字列を別の進数の文字列へ変換する関数です。

`long long` や `__int128` に収まらない巨大な数でも、筆算形式の基数変換によりオーバーフローせずに変換できます。

## 計算量

入力文字列の長さを $\lvert S \rvert$、変換元の基数を $B_1$（`from_base`）、変換先の基数を $B_2$（`to_base`）とすると、出力文字列の長さは $\lvert T \rvert \approx \lvert S \rvert \cdot \dfrac{\log B_1}{\log B_2}$ です。

| 項目 | 計算量 |
| :--- | :--- |
| 時間計算量 | $O(\lvert S \rvert \cdot \lvert T \rvert) = O(\lvert S \rvert^2)$ |
| 空間計算量 | $O(\lvert S \rvert + \lvert T \rvert)$ |

## 使い方

### インクルード

```cpp
#include "math/base.hpp"
```

### 関数シグネチャ

```cpp
inline std::string base_convert(const std::string& s, long long from_base,
                                long long to_base);
```

- **引数**
  - `s`: `from_base` 進数で表された整数文字列（先頭の `'-'` による負数、先頭ゼロ、大文字 `'A'-'Z'` および小文字 `'a'-'z'` に対応）
  - `from_base`: 変換元の基数（ $2$ 以上 $36$ 以下）
  - `to_base`: 変換先の基数（ $2$ 以上 $36$ 以下）
- **戻り値**
  - `to_base` 進数に変換された文字列（10 以上の桁は大文字 `'A'-'Z'` を使用、余分な先頭ゼロなし）。
  - 値が 0 の場合や空文字列が渡された場合は `"0"` を返します（`"-0"` にはなりません）。

## 使用例

```cpp
#include <iostream>
#include <string>
#include "math/base.hpp"

int main() {
  std::cout << base_convert("255", 10, 16) << "\n";        // FF
  std::cout << base_convert("ff", 16, 2) << "\n";          // 11111111
  std::cout << base_convert("-42", 10, 2) << "\n";         // -101010
  std::cout << base_convert("000", 10, 16) << "\n";        // 0

  // 64bit に収まらない巨大数も変換可能
  std::string huge = "123456789012345678901234567890";
  std::cout << base_convert(huge, 10, 36) << "\n";
}
```

## 注意点

- **基数の範囲**: `from_base`, `to_base` はともに $2$ 以上 $36$ 以下である必要があります（範囲外は `assert` で異常終了します）。
- **許可される文字**:
  - 入力に使える文字は先頭の `'-'` と `'0'-'9'`, `'A'-'Z'`, `'a'-'z'` のみです。先頭の `'+'`、空白、小数点などは `assert(false)` で落ちます。
  - 各桁の数値は `from_base` 未満である必要があります（例: 2進数に `'2'` を渡すと `assert` で落ちます）。
- **出力の大文字小文字**: 入力は小文字・大文字どちらでも受け付けますが、出力の $10 \sim 35$ にあたる文字は常に **大文字 `'A'-'Z'`** です。
- **計算量の上限**: $O(\lvert S \rvert^2)$ のため、桁数が数千〜1万桁程度までが実用的な目安です。 $10^5$ 桁以上の入力では TLE になります。
