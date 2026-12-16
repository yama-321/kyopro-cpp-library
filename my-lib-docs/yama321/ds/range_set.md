# 区間 set (`yama321/ds/range_set.hpp`)

対応ヘッダ: [`my-lib/yama321/ds/range_set.hpp`](../../../my-lib/yama321/ds/range_set.hpp)

## 概要

整数の集合を互いに素な **閉区間** $[l, r]$ の集まりとして `std::set` で管理するデータ構造です。

単一点および閉区間の追加・削除、包含判定（点・部分包含・完全包含）、`mex`（ $x$ 以上で集合に含まれない最小の整数）の取得、全体の要素数（合計長）の取得を高速に行えます。重複・隣接する区間は自動で結合され、新規追加・削除された区間ごとのコールバックにも対応しています。

## 計算量

管理されている区間数を $N$、クエリ回数を $Q$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `insert(x)` / `insert(l, r)` / `insert(l, r, f)` | 償却 $O(\log N)$ | 1回あたり最悪 $O((k+1)\log N)$（ $k$ は影響を受ける区間数）+ コールバックのコスト |
| `erase(x)` / `erase(l, r)` / `erase(l, r, f)` | 償却 $O(\log N)$ | 同上 |
| `get_node(x)` / `contains(x)` | $O(\log N)$ | |
| `contains_any(l, r)` / `contains_all(l, r)` | $O(\log N)$ | |
| `mex(x)` | $O(\log N)$ | |
| `get_total_length()` / `get_set()` | $O(1)$ | |

- **空間計算量**: $O(N)$（ $Q$ 回の操作後でも $N = O(Q)$ ）

## 使い方

### インクルード

```cpp
#include "yama321/ds/range_set.hpp"
```

### クラスと内部型

- クラス名: `range_set`（テンプレートなし、座標型 `ll` は `long long`）
- 内部ノード型 `Node`: `struct Node { ll l, r; };`

### メソッド一覧

| メソッド | 説明 |
| :--- | :--- |
| `range_set()` | 空の区間集合を構築する |
| `void insert(ll x)` | 地点 `x`（区間 $[x, x]$）を追加する |
| `void insert(ll l, ll r)` | 閉区間 $[l, r]$ を追加する（隣接・重複区間は自動結合） |
| `void insert(ll l, ll r, F&& on_inserted)` | 上記に加え、**新規に追加された区間**ごとに左から昇順に `on_inserted(el, er)` を呼ぶ |
| `void erase(ll x)` | 地点 `x` を削除する |
| `void erase(ll l, ll r)` | 閉区間 $[l, r]$ を削除する |
| `void erase(ll l, ll r, F&& on_erased)` | 上記に加え、**実際に削除された区間**ごとに左から昇順に `on_erased(el, er)` を呼ぶ |
| `std::optional<Node> get_node(ll x) const` | 地点 `x` を含む極大な閉区間 `{l, r}` を返す（含まれなければ `std::nullopt`） |
| `bool contains(ll x) const` | 地点 `x` が集合に含まれているか判定する |
| `bool contains_any(ll l, ll r) const` | 閉区間 $[l, r]$ に1点以上含まれているか判定する |
| `bool contains_all(ll l, ll r) const` | 閉区間 $[l, r]$ が完全に含まれているか判定する |
| `ll mex(ll x = 0) const` | `x` 以上で集合に含まれていない最小の整数を返す |
| `ll get_total_length() const` | 集合に含まれている整数の総数（全区間の合計長）を返す |
| `const std::set<Node, NodeComp>& get_set() const` | 内部の `std::set` への定数参照を返す（全区間の走査・デバッグ用） |

## 使用例

```cpp
#include <iostream>
#include "yama321/ds/range_set.hpp"

int main() {
  range_set rs;

  rs.insert(0, 2);  // {0, 1, 2}
  rs.insert(4);     // {0, 1, 2, 4}
  std::cout << "mex(0) = " << rs.mex() << "\n";   // 3

  // 新規に追加された区間のみコールバックが呼ばれる
  long long newly_added = 0;
  rs.insert(2, 5, [&](long long l, long long r) {
    // [3, 3] と [5, 5] が順に呼ばれる
    newly_added += (r - l + 1);
  });
  std::cout << "newly_added = " << newly_added << "\n";  // 2
  std::cout << "mex(0) = " << rs.mex() << "\n";          // 6

  rs.erase(3, 4);  // [0, 2], [5, 5]
  std::cout << "total = " << rs.get_total_length() << "\n";  // 4
  std::cout << "contains_all(0, 2) = " << rs.contains_all(0, 2) << "\n";  // 1
  std::cout << "contains_any(3, 4) = " << rs.contains_any(3, 4) << "\n";  // 0

  for (const auto& [l, r] : rs.get_set()) {
    std::cout << "[" << l << ", " << r << "]\n";
  }
}
```

## 注意点

- **閉区間 $[l, r]$ で扱う**: 半開区間 $[l, r)$ ではありません。例えば `[1, 3]` と `[4, 5]` は隣接しているため自動で `[1, 5]` にマージされます。
- **`l > r`（空区間）の挙動**:
  - `insert(l, r)` / `erase(l, r)` は何もしません。
  - `contains_any(l, r)` は `false` を返します。
  - `contains_all(l, r)` は `true` を返します。
- **コールバック内での再入禁止**: `insert` / `erase` のコールバック内から、その `range_set` 自身を参照・変更しないでください。内部の `std::set` や `total_length` が更新途中の状態です。
- **コールバックのスキップ仕様**: `insert(l, r, f)` では既に集合に含まれていた部分はスキップされ、新しく追加された区間のみが呼ばれます。`erase(l, r, f)` では元々含まれていなかった部分はスキップされます。
- **`long long` のオーバーフローに注意**: `LLONG_MIN` や `LLONG_MAX` 付近の座標を挿入すると、区間長 `r - l + 1`、`total_length`、区間分割時の `l - 1` / `r + 1`、および `mex(x)` の `node->r + 1` がオーバーフローする可能性があります。実用上は $\lvert l \rvert, \lvert r \rvert \le 10^{18}$ 程度の範囲で使用してください。
- **C++ バージョン**: `std::optional` および透過比較子 (`is_transparent`) を使用しているため **C++17 以上**が必要です。
