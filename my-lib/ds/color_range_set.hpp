#ifndef COLOR_RANGE_SET_HPP
#define COLOR_RANGE_SET_HPP

#include <algorithm>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <set>

/**
 * @brief 色付き区間 set（色付きの閉区間 [l, r] を管理する）
 *
 * ```cpp
 * color_range_set<int> rs;
 * rs.assign(1, 5, 10);  // [1, 5] を色 10 で塗る
 * rs.erase(3, 4);       // [3, 4] を無色にする
 * ```
 */
template <typename Color>
class color_range_set {
 public:
  using ll = long long;

  struct Node {
    ll l, r;
    Color color;
  };

  struct NodeComp {
    using is_transparent = void;
    bool operator()(const Node& a, const Node& b) const { return a.l < b.l; }
    bool operator()(const Node& a, ll b) const { return a.l < b; }
    bool operator()(ll a, const Node& b) const { return a < b.l; }
  };

 private:
  std::set<Node, NodeComp> st;
  std::map<Color, ll> color_length;
  ll total_length = 0;

  void update_length(const Color& c, ll len) {
    auto it = color_length.find(c);
    if (it == color_length.end()) {
      if (len != 0) color_length.emplace(c, len);
    } else {
      it->second += len;
      if (it->second == 0) color_length.erase(it);
    }
    total_length += len;
  }

  template <typename F>
  void erase_impl(ll l, ll r, F&& on_erased_segment) {
    auto it = st.upper_bound(l);
    if (it != st.begin()) --it;

    std::optional<Node> left_rem, right_rem;

    while (it != st.end() && it->l <= r) {
      if (it->r < l) {
        ++it;
        continue;
      }

      ll nl = it->l, nr = it->r;
      Color nc = it->color;

      on_erased_segment(std::max(nl, l), std::min(nr, r), nc);

      if (nl < l) left_rem.emplace(Node{nl, l - 1, nc});
      if (nr > r) right_rem.emplace(Node{r + 1, nr, nc});

      update_length(nc, -(nr - nl + 1));
      it = st.erase(it);
    }

    if (left_rem) {
      st.emplace_hint(it, *left_rem);
      update_length(left_rem->color, left_rem->r - left_rem->l + 1);
    }
    if (right_rem) {
      st.emplace_hint(it, *right_rem);
      update_length(right_rem->color, right_rem->r - right_rem->l + 1);
    }
  }

  void insert_and_merge(ll l, ll r, const Color& c) {
    auto it = st.lower_bound(l);

    if (it != st.begin()) {
      auto prev_it = std::prev(it);
      if (l > std::numeric_limits<ll>::min() && prev_it->r == l - 1 &&
          prev_it->color == c) {
        l = prev_it->l;
        update_length(prev_it->color, -(prev_it->r - prev_it->l + 1));
        st.erase(prev_it);
      }
    }

    if (it != st.end() && r < std::numeric_limits<ll>::max() &&
        it->l == r + 1 && it->color == c) {
      r = it->r;
      update_length(it->color, -(it->r - it->l + 1));
      it = st.erase(it);
    }

    st.emplace_hint(it, Node{l, r, c});
    update_length(c, r - l + 1);
  }

 public:
  color_range_set() = default;

  /**
   * @brief 閉区間 [l, r] の色を削除する（無色にする）
   * @note  l > r の場合は何もしない
   *
   * ```cpp
   * rs.erase(2, 5);  // [2, 5] を無色にする
   * ```
   */
  void erase(ll l, ll r) {
    if (l > r) return;
    erase_impl(l, r, [](ll, ll, const Color&) {});
  }

  /**
   * @brief 閉区間 [l, r] の色を削除し、消えた区間ごとにコールバックを呼ぶ
   * @note  実際に色が塗られていた区間のみ左から昇順に呼ばれる。
   *        l > r の場合は何もしない。
   *        コールバック内からこの color_range_set 自身を参照・変更しないこと。
   *
   * ```cpp
   * rs.erase(2, 5, [&](long long l, long long r,
   *                    const std::optional<int>& old_c,
   *                    const std::optional<int>& new_c) {
   *   // old_c は常に値あり、new_c は常に std::nullopt
   *   long long len = r - l + 1;
   *   sum -= len * (*old_c);
   * });
   * ```
   */
  template <typename F>
  void erase(ll l, ll r, F&& on_change) {
    if (l > r) return;
    const std::optional<Color> none = std::nullopt;
    erase_impl(l, r, [&](ll el, ll er, const Color& nc) {
      on_change(el, er, std::optional<Color>(nc), none);
    });
  }

  /**
   * @brief 閉区間 [l, r] を色 c で塗りつぶす（既存の色は上書き）
   * @note  両隣に同じ色 c の区間があれば自動で結合される。
   *        l > r の場合は何もしない。
   *
   * ```cpp
   * rs.assign(1, 5, 10);  // [1, 5] を色 10 で塗る
   * ```
   */
  void assign(ll l, ll r, const Color& c) {
    if (l > r) return;
    erase_impl(l, r, [](ll, ll, const Color&) {});
    insert_and_merge(l, r, c);
  }

  /**
   * @brief 閉区間 [l, r] を色 c
   * で塗りつぶし、変化した区間ごとにコールバックを呼ぶ
   * @note
   * 実際に色が変わった区間のみ左から昇順に呼ばれる（同色上書きはスキップ）。 l
   * > r の場合は何もしない。 コールバック内からこの color_range_set
   * 自身を参照・変更しないこと。
   *
   * ```cpp
   * rs.assign(1, 5, 10, [&](long long l, long long r,
   *                         const std::optional<int>& old_c,
   *                         const std::optional<int>& new_c) {
   *   long long len = r - l + 1;
   *   if (old_c) sum -= len * (*old_c);  // 元の色があった場合
   *   if (new_c) sum += len * (*new_c);  // new_c は常に色 c
   * });
   * ```
   */
  template <typename F>
  void assign(ll l, ll r, const Color& c, F&& on_change) {
    if (l > r) return;

    ll cur = l;
    bool finished = false;
    const std::optional<Color> new_c(c);
    const std::optional<Color> none = std::nullopt;

    erase_impl(l, r, [&](ll el, ll er, const Color& nc) {
      if (cur < el) {
        on_change(cur, el - 1, none, new_c);
      }
      if (nc != c) {
        on_change(el, er, std::optional<Color>(nc), new_c);
      }
      if (er == r) {
        finished = true;
      } else {
        cur = er + 1;
      }
    });

    if (!finished) {
      on_change(cur, r, none, new_c);
    }

    insert_and_merge(l, r, c);
  }

  /**
   * @brief 地点 x を含む同色の連続区間 {l, r, color} を返す
   * @note  無色の場合は std::nullopt を返す。直接 *
   * を付ける前に有無を確認すること。
   *
   * ```cpp
   * if (auto node = rs.get_node(3)) {
   *   auto [l, r, col] = *node;
   * }
   * ```
   */
  std::optional<Node> get_node(ll x) const {
    auto it = st.upper_bound(x);
    if (it != st.begin()) {
      --it;
      if (it->l <= x && x <= it->r) {
        return *it;
      }
    }
    return std::nullopt;
  }

  /**
   * @brief 地点 x の色を取得する
   * @note  無色の場合は std::nullopt を返す。
   *
   * ```cpp
   * if (auto c = rs.get_color(3)) {
   *   int col = *c;
   * }
   * ```
   */
  std::optional<Color> get_color(ll x) const {
    if (auto node = get_node(x)) return node->color;
    return std::nullopt;
  }

  /**
   * @brief 閉区間 [l, r] に1箇所以上色が塗られているか判定する
   * @note  l > r の場合は false を返す。
   *
   * ```cpp
   * if (rs.is_colored_any(2, 6)) { ... }
   * ```
   */
  bool is_colored_any(ll l, ll r) const {
    if (l > r) return false;

    auto it = st.lower_bound(l);
    if (it != st.end() && it->l <= r) return true;
    if (it != st.begin() && std::prev(it)->r >= l) return true;
    return false;
  }

  /**
   * @brief 閉区間 [l, r] が単一の同じ色で完全に塗られているか判定する
   * @note  l > r（空区間）の場合は true を返す。
   *        異色の区間が隙間なく並んでいるだけの場合は false。
   *
   * ```cpp
   * if (rs.is_colored_same(2, 6)) { ... }
   * ```
   */
  bool is_colored_same(ll l, ll r) const {
    if (l > r) return true;

    auto it = st.upper_bound(l);
    if (it == st.begin()) return false;
    --it;
    return (it->l <= l && it->r >= r);
  }

  /**
   * @brief 色 c が塗られている合計長を取得する
   * @note  色 c が一度も塗られていない（または消えた）場合は 0 を返す。
   *
   * ```cpp
   * long long len = rs.get_length_of_color(10);
   * ```
   */
  ll get_length_of_color(const Color& c) const {
    auto it = color_length.find(c);
    return (it != color_length.end()) ? it->second : 0LL;
  }

  /**
   * @brief 何らかの色が塗られている全体の合計長を取得する
   *
   * ```cpp
   * long long total = rs.get_total_length();
   * ```
   */
  ll get_total_length() const { return total_length; }

  /**
   * @brief 内部の set への定数参照を取得する（全区間の巡回・デバッグ用）
   * @note  区間は座標の昇順・互いに素・隣接同色なしの状態になっている。
   *
   * ```cpp
   * for (const auto& [l, r, col] : rs.get_set()) {
   *   // [l, r] が色 col で塗られている
   * }
   * ```
   */
  const std::set<Node, NodeComp>& get_set() const { return st; }
};

#endif  // COLOR_RANGE_SET_HPP