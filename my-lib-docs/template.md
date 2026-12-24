# 競技プログラミング用テンプレート (`template.hpp`)

対応ヘッダ: [`my-lib/template.hpp`](../my-lib/template.hpp)

## 概要

競技プログラミングで頻出する標準ライブラリ・AtCoder Library (ACL) のインクルード、型エイリアス、定数、ループ・イテレータ用マクロ、および便利な補助関数（切り捨て・切り上げ除算、Yes/No 出力、`chmin`/`chmax`、出力ヘルパーなど）をまとめた基本テンプレートです。

## 計算量

すべてマクロ・型エイリアス・定数時間関数であり、時間・空間計算量ともに $O(1)$ です（可変長引数の出力関数は引数の個数 $k$ に対して $O(k)$）。

## 使い方

### インクルード

```cpp
#include "template.hpp"
```

インクルード時に以下が自動で読み込まれます。

- `#include <bits/stdc++.h>` および `using namespace std;`
- `#include <atcoder/all>` および `using namespace atcoder;`

### 型エイリアス

| エイリアス | 展開先 | 用途 |
| :--- | :--- | :--- |
| `ll` | `long long` | 64bit 符号付き整数 |
| `ld` | `long double` | 拡張倍精度浮動小数点数 |
| `int128` | `__int128_t` | 128bit 符号付き整数 |
| `vec<T>` | `vector<T>` | 可変長配列 |
| `mint998` | `modint998244353` | $\bmod\ 998244353$ の `atcoder::modint` |
| `mint107` | `modint1000000007` | $\bmod\ 1000000007$ の `atcoder::modint` |
| `pq_max<T, Compare = less<T>>` | `priority_queue<T, vector<T>, Compare>` | 最大値優先キュー |
| `pq_min<T, Compare = greater<T>>` | `priority_queue<T, vector<T>, Compare>` | 最小値優先キュー |

### 定数

| 定数 | 値 | 概算値 |
| :--- | :--- | :--- |
| `INF` | `1LL << 30` | 約 $1.07 \times 10^9$ |
| `LINF` | `1LL << 60` | 約 $1.15 \times 10^{18}$ |

### マクロ

| マクロ | 動作 |
| :--- | :--- |
| `rep(i, n)` | `ll i = 0` から `n - 1` まで昇順ループ（半開区間 $[0, n)$） |
| `rep(i, a, b)` | `ll i = a` から `b - 1` まで昇順ループ（半開区間 $[a, b)$） |
| `rrep(i, n)` | `ll i = n - 1` から `0` まで降順ループ |
| `rrep(i, a, b)` | `ll i = b - 1` から `a` まで降順ループ |
| `all(v)` | `(v).begin(), (v).end()` |
| `rall(x)` | `(x).rbegin(), (x).rend()` |
| `self(f)` | `this auto&& f`（C++23 Deducing this を用いた再帰ラムダ記法） |

### テンプレート関数

| 関数 | 説明 |
| :--- | :--- |
| `floor_div(a, b)` | $\lfloor a / b \rfloor$（負数にも対応した切り捨て除算） |
| `ceil_div(a, b)` | $\lceil a / b \rceil$（負数にも対応した切り上げ除算） |
| `Yes(b = true)` | `b` が真なら `"Yes\n"`、偽なら `"No\n"` を出力 |
| `No()` | `"No\n"` を出力 |
| `chmin(a, b)` | `a > b` なら `a = b` に更新して `true`、そうでなければ `false` |
| `chmax(a, b)` | `a < b` なら `a = b` に更新して `true`、そうでなければ `false` |
| `len(x)` | `x.size()` を `ll`（`long long`）型で返す（`size()` を持つ任意のコンテナに対応） |
| `print(args...)` | 引数を半角スペース区切りで出力し、末尾に改行を出力（引数なしなら改行のみ） |
| `print_flush(args...)` | 引数を半角スペース区切りで出力し、末尾に改行してフラッシュする（引数なしなら改行＋フラッシュのみ。インタラクティブ問題向け） |
| `print_sp(args...)` | 各引数の直後に半角スペースを付けて出力（改行なし。引数なしならスペース1つ） |
| `print_nn(args...)` | 引数を半角スペース区切りで出力（末尾スペース・改行なし、引数1個以上） |
| `put(args...)` | 引数を区切り文字・改行なしでそのまま連結して出力 |

## 使用例

```cpp
#include "template.hpp"

int main() {
  ll n = 5;
  vec<ll> a = {3, 1, 4, 1, 5};

  sort(all(a));
  ll mx = -LINF;
  rep(i, n) {
    chmax(mx, a[i]);
  }
  print("max:", mx);  // max: 5

  // 負数を含む切り捨て・切り上げ除算
  print(floor_div(-7LL, 3LL), ceil_div(-7LL, 3LL));  // -3 -2

  // 最小値優先キュー
  pq_min<ll> pq;
  pq.push(10);
  pq.push(3);
  print(pq.top());  // 3

  // C++23 再帰ラムダ
  auto dfs = [&](self(f), ll v) -> ll {
    if (v <= 1) return 1;
    return v * f(v - 1);
  };
  print(dfs(5));  // 120

  Yes(mx == 5);  // Yes
}
```

## 注意点

- **必要な環境**: `<bits/stdc++.h>` および `<atcoder/all>`（ACL）に依存するため、GCC / libstdc++ および ACL がインクルードパス上にある環境が必要です。また `self(f)` マクロを使う場合は **C++23**（`-std=c++23`）が必要です。
- **名前空間の展開**: `using namespace std;` と `using namespace atcoder;` がグローバルに展開されるため、標準ライブラリや ACL の識別子と衝突する変数名・関数名に注意してください。
- **`chmin` / `chmax` の型一致**: `template <class T>` で第1・第2引数が同じ型 `T` であることを要求します。例えば `ll x;` に対して `chmax(x, 0)` と書くと型推論エラーになるため、`chmax(x, 0LL)` または `chmax<ll>(x, 0)` と記述してください。
- **`floor_div` / `ceil_div` の前提**:
  - `b != 0` が必要です。
  - 内部でビット演算 `(a ^ b)` を使うため、符号付き整数型（`int`, `ll` など）に対して使用してください（浮動小数点数や符号なし整数には使えません）。
  - `LLONG_MIN / -1` などの極端なオーバーフロー境界には注意してください。
- **`rep` / `rrep` のループ変数型**: ループ変数 `i` の型は常に `ll`（`long long`）になります。
- **出力関数の違い**: `print_sp(a, b)` は末尾にもスペースが付くため、行末スペースを許容しない問題では `print_nn` や `print` を使い分けてください。
