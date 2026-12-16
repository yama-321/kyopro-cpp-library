#ifndef RANGE_SET_HPP
#define RANGE_SET_HPP

#include <algorithm>
#include <iterator>
#include <limits>
#include <optional>
#include <set>

/**
 * @brief 閉区間 [l, r] の集合を管理する区間 set
 *
 * ```cpp
 * range_set rs;
 * rs.insert(1, 5);  // [1, 5] を追加
 * rs.erase(3, 4);   // [3, 4] を削除
 * ```
 */
class range_set {
 public:
  using ll = long long;

  struct Node {
    ll l, r;
  };

  struct NodeComp {
    using is_transparent = void;
    bool operator()(const Node& a, const Node& b) const { return a.l < b.l; }
    bool operator()(const Node& a, ll b) const { return a.l < b; }
    bool operator()(ll a, const Node& b) const { return a < b.l; }
  };

 private:
  std::set<Node, NodeComp> st;
  ll total_length = 0;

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

      on_erased_segment(std::max(nl, l), std::min(nr, r));

      if (nl < l) left_rem.emplace(Node{nl, l - 1});
      if (nr > r) right_rem.emplace(Node{r + 1, nr});

      total_length -= (nr - nl + 1);
      it = st.erase(it);
    }

    if (left_rem) {
      st.emplace_hint(it, *left_rem);
      total_length += (left_rem->r - left_rem->l + 1);
    }
    if (right_rem) {
      st.emplace_hint(it, *right_rem);
      total_length += (right_rem->r - right_rem->l + 1);
    }
  }

  void insert_and_merge(ll l, ll r) {
    auto it = st.lower_bound(l);

    if (it != st.begin()) {
      auto prev_it = std::prev(it);
      if (l > std::numeric_limits<ll>::min() && prev_it->r == l - 1) {
        l = prev_it->l;
        total_length -= (prev_it->r - prev_it->l + 1);
        st.erase(prev_it);
      }
    }

    if (it != st.end() && r < std::numeric_limits<ll>::max() &&
        it->l == r + 1) {
      r = it->r;
      total_length -= (it->r - it->l + 1);
      it = st.erase(it);
    }

    st.emplace_hint(it, Node{l, r});
    total_length += (r - l + 1);
  }

 public:
  range_set() = default;

  /**
   * @brief 地点 x を削除する
   *
   * ```cpp
   * rs.erase(3);
   * ```
   */
  void erase(ll x) { erase(x, x); }

  /**
   * @brief 閉区間 [l, r] を削除する
   * @note  l > r の場合は何もしない。
   *
   * ```cpp
   * rs.erase(2, 5);  // [2, 5] を削除する
   * ```
   */
  void erase(ll l, ll r) {
    if (l > r) return;
    erase_impl(l, r, [](ll, ll) {});
  }

  /**
   * @brief 閉区間 [l, r] を削除し、消えた区間ごとにコールバックを呼ぶ
   * @note  実際に含まれていた区間のみ左から昇順に呼ばれる。
   *        l > r の場合は何もしない。
   *        コールバック内からこの range_set 自身を参照・変更しないこと。
   *
   * ```cpp
   * rs.erase(2, 5, [&](long long l, long long r) {
   *   long long len = r - l + 1;
   *   removed_sum += len;
   * });
   * ```
   */
  template <typename F>
  void erase(ll l, ll r, F&& on_erased) {
    if (l > r) return;
    erase_impl(l, r, [&](ll el, ll er) { on_erased(el, er); });
  }

  /**
   * @brief 地点 x を追加する
   *
   * ```cpp
   * rs.insert(3);
   * ```
   */
  void insert(ll x) { insert(x, x); }

  /**
   * @brief 閉区間 [l, r] を追加する
   * @note  両隣に隣接する区間があれば自動で結合される。
   *        l > r の場合は何もしない。
   *
   * ```cpp
   * rs.insert(1, 5);  // [1, 5] を追加する
   * ```
   */
  void insert(ll l, ll r) {
    if (l > r) return;
    erase_impl(l, r, [](ll, ll) {});
    insert_and_merge(l, r);
  }

  /**
   * @brief 閉区間 [l, r] を追加し、新規に追加された区間ごとにコールバックを呼ぶ
   * @note
   * もともと含まれていなかった区間のみ左から昇順に呼ばれる（既存部分はスキップ）。
   *        l > r の場合は何もしない。
   *        コールバック内からこの range_set 自身を参照・変更しないこと。
   *
   * ```cpp
   * rs.insert(1, 5, [&](long long l, long long r) {
   *   long long len = r - l + 1;
   *   added_sum += len;
   * });
   * ```
   */
  template <typename F>
  void insert(ll l, ll r, F&& on_inserted) {
    if (l > r) return;

    ll cur = l;
    bool finished = false;

    erase_impl(l, r, [&](ll el, ll er) {
      if (cur < el) {
        on_inserted(cur, el - 1);
      }
      if (er == r) {
        finished = true;
      } else {
        cur = er + 1;
      }
    });

    if (!finished) {
      on_inserted(cur, r);
    }

    insert_and_merge(l, r);
  }

  /**
   * @brief 地点 x を含む連続区間 {l, r} を返す
   * @note  含まれていない場合は std::nullopt を返す。直接 *
   * を付ける前に有無を確認すること。
   *
   * ```cpp
   * if (auto node = rs.get_node(3)) {
   *   auto [l, r] = *node;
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
   * @brief 地点 x が集合に含まれているか判定する
   *
   * ```cpp
   * if (rs.contains(3)) { ... }
   * ```
   */
  bool contains(ll x) const { return get_node(x).has_value(); }

  /**
   * @brief 閉区間 [l, r] に1箇所以上含まれているか判定する
   * @note  l > r の場合は false を返す。
   *
   * ```cpp
   * if (rs.contains_any(2, 6)) { ... }
   * ```
   */
  bool contains_any(ll l, ll r) const {
    if (l > r) return false;

    auto it = st.lower_bound(l);
    if (it != st.end() && it->l <= r) return true;
    if (it != st.begin() && std::prev(it)->r >= l) return true;
    return false;
  }

  /**
   * @brief 閉区間 [l, r] が完全に含まれているか判定する
   * @note  l > r（空区間）の場合は true を返す。
   *
   * ```cpp
   * if (rs.contains_all(2, 6)) { ... }
   * ```
   */
  bool contains_all(ll l, ll r) const {
    if (l > r) return true;

    auto it = st.upper_bound(l);
    if (it == st.begin()) return false;
    --it;
    return (it->l <= l && it->r >= r);
  }

  /**
   * @brief x 以上で集合に含まれていない最小の整数を返す（mex）
   *
   * ```cpp
   * long long m = rs.mex();    // 0 以上で含まれていない最小の整数
   * long long m2 = rs.mex(5);  // 5 以上で含まれていない最小の整数
   * ```
   */
  ll mex(ll x = 0) const {
    if (auto node = get_node(x)) return node->r + 1;
    return x;
  }

  /**
   * @brief 集合に含まれている全体の合計長を取得する
   *
   * ```cpp
   * long long total = rs.get_total_length();
   * ```
   */
  ll get_total_length() const { return total_length; }

  /**
   * @brief 内部の set への定数参照を取得する（全区間の巡回・デバッグ用）
   * @note  区間は座標の昇順・互いに素・隣接なしの状態になっている。
   *
   * ```cpp
   * for (const auto& [l, r] : rs.get_set()) {
   *   // [l, r] が集合に含まれている
   * }
   * ```
   */
  const std::set<Node, NodeComp>& get_set() const { return st; }
};

#endif  // RANGE_SET_HPP