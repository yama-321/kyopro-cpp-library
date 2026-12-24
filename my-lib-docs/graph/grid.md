# グリッド探索ユーティリティ (`graph/grid.hpp`)

対応ヘッダ: [`my-lib/graph/grid.hpp`](../../my-lib/graph/grid.hpp)

## 概要

2次元グリッド上の探索（BFS / DFS / ダイクストラ法など）でよく使う4方向・8方向の移動配列、範囲内・範囲外判定関数、および2〜4次元の座標・状態を1次元の頂点番号に変換する構造体（`ID2`, `ID3`, `ID4`）を提供するユーティリティです。

## 計算量

すべての定数参照・判定関数・エンコード／デコード操作は、時間計算量 $O(1)$、空間計算量 $O(1)$ です。

## 使い方

### インクルード

```cpp
#include "graph/grid.hpp"
```

※ ヘッダ末尾で `using namespace grid;` が記述されているため、`grid::` を付けずにそのまま利用できます。

### 方向配列

| 定数 | 要素 | 移動方向（`+y` が下、`+x` が右のとき） |
| :--- | :--- | :--- |
| `dy[4]`, `dx[4]` | `dy = {0, 1, 0, -1}`<br>`dx = {1, 0, -1, 0}` | 4近傍（右・下・左・上） |
| `dy8[8]`, `dx8[8]` | `dy8 = {0, 1, 1, 1, 0, -1, -1, -1}`<br>`dx8 = {1, 1, 0, -1, -1, -1, 0, 1}` | 8近傍（右から時計回りに斜め含む8方向） |

### 範囲判定関数

| 関数 | 説明 |
| :--- | :--- |
| `bool grid_in(const T& g, long long y, long long x)` | 座標 `(y, x)` がグリッド `g` の範囲内（`0 <= y < H && 0 <= x < W`）なら `true` |
| `bool grid_out(const T& g, long long y, long long x)` | 座標 `(y, x)` がグリッド `g` の範囲外なら `true`（`!grid_in(g, y, x)`） |

`g` は `std::vector<std::string>` や `std::vector<std::vector<int>>` など、`.size()` と `g[0].size()` を持つ2次元コンテナに対応しています。

### 多次元 ⇔ 1次元インデックス変換構造体

グリッドを [`bfs.hpp`](./bfs.md) や [`dijkstra.hpp`](./dijkstra.md) のような1次元頂点番号のグラフとして扱うときに便利です。

| 構造体 | 対応範囲 | `size()` | `enc(...)` | `dec(v)` の戻り値 |
| :--- | :--- | :--- | :--- | :--- |
| `ID2(h, w)` | `(y, x)` ⇔ `[0, h * w)` | `h * w` | `enc(y, x)` | `std::pair<long long, long long>` `{y, x}` |
| `ID3(s, h, w)` | `(k, y, x)` ⇔ `[0, s * h * w)` | `s * h * w` | `enc(k, y, x)` | `std::tuple<long long, long long, long long>` `{k, y, x}` |
| `ID4(s, t, h, w)` | `(a, b, y, x)` ⇔ `[0, s * t * h * w)` | `s * t * h * w` | `enc(a, b, y, x)` | `std::tuple<long long, long long, long long, long long>` `{a, b, y, x}` |

## 使用例

```cpp
#include <iostream>
#include <string>
#include <vector>
#include "graph/bfs.hpp"
#include "graph/grid.hpp"

int main() {
  long long H = 3, W = 4;
  std::vector<std::string> S = {
      "S..#",
      ".#..",
      "...G",
  };

  ID2 id(H, W);
  bfs g(id.size());
  long long start = -1, goal = -1;

  for (long long y = 0; y < H; ++y) {
    for (long long x = 0; x < W; ++x) {
      if (S[y][x] == '#') continue;
      if (S[y][x] == 'S') start = id.enc(y, x);
      if (S[y][x] == 'G') goal = id.enc(y, x);

      for (int dir = 0; dir < 4; ++dir) {
        long long ny = y + dy[dir];
        long long nx = x + dx[dir];
        if (grid_out(S, ny, nx) || S[ny][nx] == '#') continue;
        g.add_edge(id.enc(y, x), id.enc(ny, nx));
      }
    }
  }

  g.build(start);
  std::cout << "dist = " << g.dist(goal) << "\n";  // 5

  // 1次元IDから2次元座標へ復元
  auto [gy, gx] = id.dec(goal);
  std::cout << "goal = (" << gy << ", " << gx << ")\n";  // (2, 3)
}
```

## 注意点

- **グローバル名前空間への展開**: ヘッダ末尾で `using namespace grid;` を行っているため、`dy`, `dx`, `dy8`, `dx8`, `grid_in`, `grid_out`, `ID2`, `ID3`, `ID4` がグローバルに展開されます。同名のグローバル変数・関数を定義しないよう注意してください。
- **座標の引数の順番は `(y, x)`**: すべての関数・構造体で「行（縦）`y`、列（横）`x`」の順で統一されています。数学的な `(x, y)` と取り違えないようにしてください。
- **`grid_in` / `grid_out` の前提**: 全行の長さが等しい長方形グリッドを想定しており、横幅 `W` は `g[0].size()` から取得しています（行によって長さが異なるジャグ配列には使えません）。
- **`ID2` / `ID3` / `ID4` の型**: 内部の計算と戻り値はすべて `long long` に統一されています。総状態数 `size()` が `LLONG_MAX` を超えない範囲で使用してください。
- **`enc` / `dec` の範囲・ゼロ除算**: 範囲チェックを行いません。特に `dec(v)` は `w`（`ID3` では `h`, `w`、`ID4` では `t`, `h`, `w`）による除算・剰余を行うため、各次元が正であり `0 <= v < size()` である必要があります。
