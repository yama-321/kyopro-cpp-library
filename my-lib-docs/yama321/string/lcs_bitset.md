# Bitset 高速化 LCS 復元 (`yama321/string/lcs_bitset.hpp`)

対応ヘッダ: [`my-lib/yama321/string/lcs_bitset.hpp`](../../../my-lib/yama321/string/lcs_bitset.hpp)

## 概要

2つの文字列 `s`, `t` の最長共通部分列（Longest Common Subsequence: LCS）を **1つ復元して返す** 関数です。

64bit ワード単位のビット並列 DP（bitset 高速化）と Hirschberg 法（分割統治による線形空間復元）を組み合わせることで、通常の $O(\lvert s \rvert \lvert t \rvert)$ DP に比べて約 64 倍高速かつ省メモリで動作します。

## 計算量

文字列長を $N = \lvert s \rvert, M = \lvert t \rvert$、文字種数を $\Sigma = 256$、ワードサイズを $w = 64$ とします。

| 項目 | 計算量 |
| :--- | :--- |
| 時間計算量 | $O\left(\dfrac{NM}{64} + N + M\right)$ |
| 空間計算量 | $O(\min(N, M))$（内部バッファに約 $32 \cdot \min(N, M)$ バイト） |

※ 内部で短い方の文字列を列側（ビット並列側）に自動スワップし、Hirschberg 法の分割統治により全体計算量の定数倍も約 $2$ 倍に抑えています。

## 使い方

### インクルード

```cpp
#include "yama321/string/lcs_bitset.hpp"
```

### 関数シグネチャ

```cpp
inline std::string lcs_bitset(std::string_view s, std::string_view t);
```

- **引数**
  - `s`, `t`: 対象の文字列（`std::string_view` のため、`std::string` や文字列リテラルをコピーなしでそのまま渡せます）
- **戻り値**
  - `s` と `t` の最長共通部分列の1つを表す `std::string`。
  - 共通する文字がない場合や、どちらか一方が空文字列の場合は `""` を返します。

## 使用例

```cpp
#include <iostream>
#include <string>
#include "yama321/string/lcs_bitset.hpp"

int main() {
  std::string s = "abcbdab";
  std::string t = "bdcaba";

  std::string res = lcs_bitset(s, t);
  std::cout << "len = " << res.size() << ", lcs = " << res << "\n";
  // len = 4, lcs = bcba など

  // 文字列リテラルもそのまま渡せる
  std::string res2 = lcs_bitset("axyb", "abyxb");
  // "ayb" または "axb"
  std::cout << res2 << "\n";
}
```

## 注意点

- **対象はバイト列（文字列）のみ**: 各文字を `unsigned char`（ $0 \sim 255$ ）としてビットマスクを構築しているため、`std::string` / `std::string_view`（ASCII 文字列やバイト列）専用です。一般の整数列にはそのまま使えません。
- **復元結果の一意性**: LCS が複数存在する場合、そのうちのいずれか1つを返します（辞書順最小などは保証されません）。
- **C++ バージョン**: `std::string_view` を使用しているため **C++17 以上**が必要です。
- **メモリ使用量の目安**: `mask_buf` として $256 \times \lceil \min(N, M) / 64 \rceil$ 個の `uint64_t` を確保します（ $\min(N, M) = 10^5$ で約 3.2 MB 程度）。非常に長い文字列でも通常の $O(NM)$ DP テーブルと比べて圧倒的に省メモリです。
- **内部名前空間**: `lcs_bitset_detail` は実装詳細用の名前空間であるため、直接呼び出さず `lcs_bitset` のみを使用してください。
