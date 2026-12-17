#ifndef ORDERED_SET_HPP
#define ORDERED_SET_HPP

#include <algorithm>
#include <cassert>
#include <compare>
#include <concepts>
#include <cstddef>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <ostream>
#include <utility>

/**
 * @brief 順序統計木ベースの ordered_set（k番目取得・順位計算に対応した set）
 * @note  GCC 拡張 (__gnu_pbds::tree) を使用。ランダムアクセスイテレータを提供し、
 *        イテレータ間の差分で順位（order_of_key）を O(log N) で計算できる。
 *
 * ```cpp
 * ordered_set<int> os = {10, 30, 20};
 * int v = os.get(1);                      // 20 (0-indexed)
 * auto it = os.lower_bound(20);
 * auto rank = it - os.begin();            // 1
 * ```
 */
template <typename T, typename Compare = std::less<T>>
class ordered_set {
 private:
#ifdef _GLIBCXX_DEBUG
  struct Key {
    T value;

    friend std::ostream& operator<<(std::ostream& os, const Key& k) {
      if constexpr (requires(std::ostream& s, const T& v) { s << v; }) {
        return os << k.value;
      } else {
        return os << '?';
      }
    }
  };

  struct KeyCompare {
    Compare comp;

    KeyCompare() = default;
    explicit KeyCompare(const Compare& comp) : comp(comp) {}

    bool operator()(const Key& a, const Key& b) const {
      return comp(a.value, b.value);
    }
  };

  using Base = __gnu_pbds::tree<Key, __gnu_pbds::null_type, KeyCompare,
                                __gnu_pbds::rb_tree_tag,
                                __gnu_pbds::tree_order_statistics_node_update>;

  static const T& unwrap(const Key& k) { return k.value; }
  static Key wrap(const T& x) { return Key{x}; }
  static KeyCompare wrap_comp(const Compare& comp) { return KeyCompare(comp); }
#else
  using Base = __gnu_pbds::tree<T, __gnu_pbds::null_type, Compare,
                                __gnu_pbds::rb_tree_tag,
                                __gnu_pbds::tree_order_statistics_node_update>;

  static const T& unwrap(const T& x) { return x; }
  static const T& wrap(const T& x) { return x; }
  static const Compare& wrap_comp(const Compare& comp) { return comp; }
#endif

  Base tree;

 public:
  /**
   * @brief ordered_set 用のランダムアクセスイテレータ
   * @note  単一ステップ移動 (++ / --) は償却 O(1)、
   *        ランダムアクセス (+= / -= / + / - / [] / <=>) は O(log N)。
   */
  class Iterator {
   private:
    friend class ordered_set;

    const Base* tree = nullptr;
    typename Base::const_iterator it{};

    Iterator(const Base* tree, typename Base::const_iterator it)
        : tree(tree), it(it) {}

    std::ptrdiff_t index() const {
      if (it == tree->end()) return static_cast<std::ptrdiff_t>(tree->size());
      return static_cast<std::ptrdiff_t>(tree->order_of_key(*it));
    }

   public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    Iterator() = default;

    reference operator*() const { return unwrap(*it); }
    pointer operator->() const { return &unwrap(*it); }

    Iterator& operator++() {
      ++it;
      return *this;
    }
    Iterator operator++(int) {
      auto tmp = *this;
      ++(*this);
      return tmp;
    }
    Iterator& operator--() {
      --it;
      return *this;
    }
    Iterator operator--(int) {
      auto tmp = *this;
      --(*this);
      return tmp;
    }

    Iterator& operator+=(difference_type n) {
      if (n == 0) return *this;
      if (n == 1) {
        ++it;
        return *this;
      }
      if (n == -1) {
        --it;
        return *this;
      }
      difference_type idx = index() + n;
      assert(0 <= idx && idx <= static_cast<difference_type>(tree->size()));
      it = (idx == static_cast<difference_type>(tree->size()))
               ? tree->end()
               : tree->find_by_order(static_cast<std::size_t>(idx));
      return *this;
    }
    Iterator& operator-=(difference_type n) { return *this += -n; }

    Iterator operator+(difference_type n) const {
      auto tmp = *this;
      return tmp += n;
    }
    friend Iterator operator+(difference_type n, Iterator iter) {
      return iter += n;
    }
    Iterator operator-(difference_type n) const {
      auto tmp = *this;
      return tmp -= n;
    }
    difference_type operator-(const Iterator& rhs) const {
      return index() - rhs.index();
    }

    reference operator[](difference_type n) const { return *(*this + n); }

    friend bool operator==(const Iterator& lhs, const Iterator& rhs) {
      return lhs.it == rhs.it;
    }
    friend std::strong_ordering operator<=>(const Iterator& lhs,
                                            const Iterator& rhs) {
      if (lhs.it == rhs.it) return std::strong_ordering::equal;
      return lhs.index() <=> rhs.index();
    }
  };

  using key_type = T;
  using value_type = T;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using key_compare = Compare;
  using value_compare = Compare;
  using reference = const T&;
  using const_reference = const T&;
  using iterator = Iterator;
  using const_iterator = Iterator;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  // コンストラクタ・代入

  ordered_set() = default;

  explicit ordered_set(const Compare& comp) : tree(wrap_comp(comp)) {}

  template <typename InputIt>
  ordered_set(InputIt first, InputIt last, const Compare& comp = Compare())
      : tree(wrap_comp(comp)) {
    insert(first, last);
  }

  ordered_set(std::initializer_list<T> init, const Compare& comp = Compare())
      : tree(wrap_comp(comp)) {
    insert(init);
  }

  ordered_set& operator=(std::initializer_list<T> init) {
    clear();
    insert(init);
    return *this;
  }

  // イテレータ

  iterator begin() const { return Iterator(&tree, tree.begin()); }
  iterator end() const { return Iterator(&tree, tree.end()); }
  const_iterator cbegin() const { return begin(); }
  const_iterator cend() const { return end(); }
  reverse_iterator rbegin() const { return reverse_iterator(end()); }
  reverse_iterator rend() const { return reverse_iterator(begin()); }
  const_reverse_iterator crbegin() const { return rbegin(); }
  const_reverse_iterator crend() const { return rend(); }

  // 容量

  /// 集合が空か判定する
  bool empty() const { return tree.empty(); }

  /// 要素数を返す
  size_type size() const { return tree.size(); }

  // 変更

  /// 全要素を削除する
  void clear() { tree.clear(); }

  /**
   * @brief 要素 x を挿入する
   * @note  戻り値は {挿入位置（または既存要素）のイテレータ, 新規挿入されたか}。
   *
   * ```cpp
   * auto [it, ok] = os.insert(42);
   * ```
   */
  std::pair<iterator, bool> insert(const T& x) {
    auto [it, ok] = tree.insert(wrap(x));
    return {Iterator(&tree, it), ok};
  }

  /// 範囲 [first, last) の要素を挿入する
  template <typename InputIt>
  void insert(InputIt first, InputIt last) {
    for (; first != last; ++first) tree.insert(wrap(*first));
  }

  /// 初期化子リストの要素を挿入する
  void insert(std::initializer_list<T> init) {
    insert(init.begin(), init.end());
  }

  /// 引数から要素を構築して挿入する
  template <typename... Args>
  std::pair<iterator, bool> emplace(Args&&... args) {
    return insert(T(std::forward<Args>(args)...));
  }

  /// イテレータ pos が指す要素を削除し、次の要素へのイテレータを返す
  iterator erase(iterator pos) { return Iterator(&tree, tree.erase(pos.it)); }

  /// 範囲 [first, last) の要素を削除し、last を返す
  iterator erase(iterator first, iterator last) {
    while (first != last) first = erase(first);
    return last;
  }

  /// 値 x を削除し、削除された要素数 (0 または 1) を返す
  size_type erase(const T& x) { return tree.erase(wrap(x)) ? 1 : 0; }

  /// 他の ordered_set と内容を交換する
  void swap(ordered_set& other) { tree.swap(other.tree); }

  // 検索

  /// 値 x の個数 (0 または 1) を返す
  size_type count(const T& x) const {
    return tree.find(wrap(x)) != tree.end() ? 1 : 0;
  }

  /// 値 x が集合に含まれているか判定する
  bool contains(const T& x) const { return tree.find(wrap(x)) != tree.end(); }

  /// 値 x を検索し、見つかればそのイテレータ、なければ end() を返す
  iterator find(const T& x) const {
    return Iterator(&tree, tree.find(wrap(x)));
  }

  /// x 以上の最小要素へのイテレータを返す
  iterator lower_bound(const T& x) const {
    return Iterator(&tree, tree.lower_bound(wrap(x)));
  }

  /// x より大きい最小要素へのイテレータを返す
  iterator upper_bound(const T& x) const {
    return Iterator(&tree, tree.upper_bound(wrap(x)));
  }

  /// {lower_bound(x), upper_bound(x)} を返す
  std::pair<iterator, iterator> equal_range(const T& x) const {
    return {lower_bound(x), upper_bound(x)};
  }

  /**
   * @brief 0-indexed で i 番目の要素を取得する
   * @note  計算量 O(log N)。0 <= i < size() であること。
   *
   * ```cpp
   * int v = os.get(0);  // 最小要素
   * ```
   */
  const T& get(size_type i) const {
    assert(i < size());
    return unwrap(*tree.find_by_order(i));
  }

  // コンテナ同士の比較（C++20: ==, !=, <, <=, >, >=, <=>）

  friend bool operator==(const ordered_set& lhs, const ordered_set& rhs)
    requires requires(const T& a, const T& b) {
      { a == b } -> std::convertible_to<bool>;
    }
  {
    return lhs.size() == rhs.size() &&
           std::equal(lhs.tree.begin(), lhs.tree.end(), rhs.tree.begin(),
                      [](const auto& a, const auto& b) {
                        return unwrap(a) == unwrap(b);
                      });
  }

  friend auto operator<=>(const ordered_set& lhs, const ordered_set& rhs)
    requires std::three_way_comparable<T> ||
             requires(const T& a, const T& b) {
               { a < b } -> std::convertible_to<bool>;
             }
  {
    return std::lexicographical_compare_three_way(
        lhs.tree.begin(), lhs.tree.end(), rhs.tree.begin(), rhs.tree.end(),
        [](const auto& raw_a, const auto& raw_b) {
          const T& a = unwrap(raw_a);
          const T& b = unwrap(raw_b);
          if constexpr (std::three_way_comparable<T>) {
            return a <=> b;
          } else {
            if (a < b) return std::weak_ordering::less;
            if (b < a) return std::weak_ordering::greater;
            return std::weak_ordering::equivalent;
          }
        });
  }
};

#endif  // ORDERED_SET_HPP
