# 色付き区間 set (`yama321/ds/color_range_set.hpp`)

対応ヘッダ: [`my-lib/yama321/ds/color_range_set.hpp`](../../../my-lib/yama321/ds/color_range_set.hpp)

## 概要

整数座標上の色付き **閉区間** $[l, r]$ の集合を `std::set` で管理するデータ構造（いわゆる ODT / 色付き区間を管理する set）です。

区間の塗りつぶし（上書き）や削除、点の色の取得、色ごとの合計長・全体の合計長の管理に対応しています。隣接する同色区間は自動的にマージされ、変化した区間ごとにコールバック関数を呼び出す機能も備えています。

## 計算量

管理されている区間数を $N$、現在塗られている色の種類数を $C$、クエリ回数を $Q$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `assign(l, r, c)` / `assign(l, r, c, f)` | 償却 $O(\log N + \log C)$ | 1回あたり最悪 $O((k+1)(\log N + \log C))$（ $k$ は影響を受ける区間数）+ コールバックのコスト |
| `erase(l, r)` / `erase(l, r, f)` | 償却 $O(\log N + \log C)$ | 同上 |
| `get_node(x)` / `get_color(x)` | $O(\log N)$ | |
| `is_colored_any(l, r)` | $O(\log N)$ | |
| `is_colored_same(l, r)` | $O(\log N)$ | |
| `get_length_of_color(c)` | $O(\log C)$ | |
| `get_total_length()` / `get_set()` | $O(1)$ | |

- **空間計算量**: $O(N + C)$（ $Q$ 回の操作後でも $N = O(Q)$ ）

## 使い方

### インクルード

```cpp
#include "yama321/ds/color_range_set.hpp"
```

### クラス宣言と内部型

```cpp
template <typename Color>
class color_range_set;
```

- 座標型 `ll` は `long long` です。
- 内部ノード型 `Node`: `struct Node { ll l, r; Color color; };`

### メソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `color_range_set()` | 空の色付き区間集合を構築する |
| `void assign(ll l, ll r, const Color& c)` | 閉区間 $[l, r]$ を色 `c` で塗りつぶす（既存の色は上書き、隣接同色は自動結合） |
| `void assign(ll l, ll r, const Color& c, F&& on_change)` | 上記に加え、**実際に色が変わった区間**ごとに左から昇順にコールバックを呼ぶ（同色上書きはスキップ） |
| `void erase(ll l, ll r)` | 閉区間 $[l, r]$ の色を削除する（無色にする） |
| `void erase(ll l, ll r, F&& on_change)` | 上記に加え、**実際に色が塗られていた区間**ごとに左から昇順にコールバックを呼ぶ |
| `std::optional<Node> get_node(ll x) const` | 地点 `x` を含む同色の極大閉区間 `{l, r, color}` を返す（無色なら `std::nullopt`） |
| `std::optional<Color> get_color(ll x) const` | 地点 `x` の色を返す（無色なら `std::nullopt`） |
| `bool is_colored_any(ll l, ll r) const` | 閉区間 $[l, r]$ に1箇所以上色が塗られているか判定する |
| `bool is_colored_same(ll l, ll r) const` | 閉区間 $[l, r]$ が単一の同じ色で完全に塗られているか判定する |
| `ll get_length_of_color(const Color& c) const` | 色 `c` が塗られている合計長を返す（存在しなければ `0`） |
| `ll get_total_length() const` | 何らかの色が塗られている全体の合計長を返す |
| `const std::set<Node, NodeComp>& get_set() const` | 内部の `std::set` への定数参照を返す（全区間の走査・デバッグ用） |

### コールバック `on_change` のシグネチャ

```cpp
void on_change(long long l, long long r,
               const std::optional<Color>& old_c,
               const std::optional<Color>& new_c);
```

- `assign` の場合: `new_c` には常に塗りつぶす色 `c` が入ります。元々無色だった区間は `old_c == std::nullopt`、別の色だった区間は `old_c == 元の色` となります。既に色 `c` だった部分は呼ばれません。
- `erase` の場合: `old_c` には常に元の色が入り、`new_c` は常に `std::nullopt` になります。元々無色だった部分は呼ばれません。

## 使用例

```cpp
#include <iostream>
#include <optional>
#include "yama321/ds/color_range_set.hpp"

int main() {
  color_range_set<int> rs;
  long long weighted_sum = 0;

  // コールバックで重み付き総和 (長さ × 色) を差分更新
  auto on_change = [&](long long l, long long r,
                       const std::optional<int>& old_c,
                       const std::optional<int>& new_c) {
    long long len = r - l + 1;
    if (old_c) weighted_sum -= len * (*old_c);
    if (new_c) weighted_sum += len * (*new_c);
  };

  rs.assign(1, 5, 10, on_change);  // [1, 5]: 色 10 -> sum = 50
  rs.assign(4, 8, 20, on_change);  // [1, 3]: 10, [4, 8]: 20 -> sum = 30 + 100 = 130
  rs.erase(2, 4, on_change);       // [1, 1]: 10, [5, 8]: 20 -> sum = 10 + 80 = 90

  std::cout << "weighted_sum = " << weighted_sum << "\n";            // 90
  std::cout << "color 20 len = " << rs.get_length_of_color(20) << "\n";  // 4
  std::cout << "total len    = " << rs.get_total_length() << "\n";   // 5

  if (auto node = rs.get_node(6)) {
    auto [l, r, col] = *node;
    std::cout << "[" << l << ", " << r << "] color=" << col << "\n";  // [5, 8] color=20
  }

  for (const auto& [l, r, col] : rs.get_set()) {
    std::cout << "[" << l << ", " << r << "]: " << col << "\n";
  }
}
```

## 注意点

- **閉区間 $[l, r]$ で扱う**: 半開区間 $[l, r)$ ではありません。例えば `[1, 3]` の長さは `3 - 1 + 1 = 3` です。
- **`l > r`（空区間）の挙動**:
  - `assign` / `erase` は何もしません。
  - `is_colored_any(l, r)` は `false` を返します。
  - `is_colored_same(l, r)` は `true` を返します（空区間は条件を自明に満たす扱い）。
- **`is_colored_same` の仕様**: 異色の区間が隙間なく並んでいる場合は `false` です（単一の色で完全に覆われているときのみ `true`）。
- **コールバック内での再入禁止**: `assign` / `erase` に渡すコールバック関数内から、その `color_range_set` 自身を参照（`get_node`, `get_total_length` 等）したり変更したりしないでください。内部状態が更新途中のため未定義動作や不整合が起きます。
- **`Color` 型の要件**: 内部で `std::map<Color, ll>` と色比較を行うため、`Color` は `<` 演算子および `==` / `!=` 演算子をサポートしている必要があります。
- **`long long` のオーバーフローに注意**: 座標に `LLONG_MIN` や `LLONG_MAX` 付近の値を使うと、区間分割時の `l - 1`, `r + 1` や区間長 `r - l + 1`・`total_length` がオーバーフローする恐れがあります。実用上は $\lvert l \rvert, \lvert r \rvert \le 10^{18}$ 程度の範囲で使用してください。
- **C++ バージョン**: `std::optional` および透過比較子 (`is_transparent`) を使用しているため **C++17 以上**が必要です。
