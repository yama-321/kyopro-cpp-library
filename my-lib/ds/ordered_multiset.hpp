#ifndef ORDERED_MULTISET_HPP
#define ORDERED_MULTISET_HPP

#include <algorithm>
#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <ostream>
#include <utility>

#include "ordered_set.hpp"

/**
 * @brief 順序統計木ベースの ordered_multiset（重複を許す ordered_set）
 * @note  ordered_set を拡張し、各要素に一意の ID を付与することで重複要素を管理する。
 *        k 番目取得 (get) やランダムアクセスイテレータによる順位・個数計算に O(log N)
 *        で対応する。
 *
 * ```cpp
 * ordered_multiset<int> ms = {10, 20, 20, 30};
 * int v = ms.get(2);                      // 20 (0-indexed)
 * auto cnt = ms.count(20);                // 2 (O(log N))
 * ms.erase_one(20);                       // 20 を1つだけ削除
 * ```
 */
template <typename T, typename Compare = std::less<T>>
class ordered_multiset {
 private:
  static constexpr std::uint64_t kMinId = 0;
  static constexpr std::uint64_t kMaxId =
      std::numeric_limits<std::uint64_t>::max();

  struct Entry {
    T value;
    std::uint64_t id;

    friend std::ostream& operator<<(std::ostream& os, const Entry& e) {
      if constexpr (requires(std::ostream& s, const T& v) { s << v; }) {
        return os << '(' << e.value << ", " << e.id << ')';
      } else {
        return os << "(?, " << e.id << ')';
      }
    }
  };

  struct EntryCompare {
    Compare comp;

    EntryCompare() = default;
    explicit EntryCompare(const Compare& comp) : comp(comp) {}

    bool operator()(const Entry& a, const Entry& b) const {
      if (comp(a.value, b.value)) return true;
      if (comp(b.value, a.value)) return false;
      return a.id < b.id;
    }
  };

  using Set = ordered_set<Entry, EntryCompare>;

  Compare comp{};
  Set set;
  std::uint64_t next_id = 1;

 public:
  /**
   * @brief ordered_multiset 用のランダムアクセスイテレータ
   * @note  単一ステップ移動 (++ / --) は償却 O(1)、
   *        ランダムアクセス (+= / -= / + / - / [] / <=>) は O(log N)。
   */
  class Iterator {
   private:
    friend class ordered_multiset;

    typename Set::iterator it{};

    explicit Iterator(typename Set::iterator it) : it(it) {}

   public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    Iterator() = default;

    reference operator*() const { return it->value; }
    pointer operator->() const { return &(it->value); }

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
      it += n;
      return *this;
    }
    Iterator& operator-=(difference_type n) {
      it -= n;
      return *this;
    }

    Iterator operator+(difference_type n) const { return Iterator(it + n); }
    friend Iterator operator+(difference_type n, const Iterator& iter) {
      return Iterator(n + iter.it);
    }
    Iterator operator-(difference_type n) const { return Iterator(it - n); }
    difference_type operator-(const Iterator& rhs) const {
      return it - rhs.it;
    }

    reference operator[](difference_type n) const { return it[n].value; }

    friend bool operator==(const Iterator& lhs, const Iterator& rhs) {
      return lhs.it == rhs.it;
    }
    friend std::strong_ordering operator<=>(const Iterator& lhs,
                                            const Iterator& rhs) {
      return lhs.it <=> rhs.it;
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

  ordered_multiset() = default;

  explicit ordered_multiset(const Compare& comp)
      : comp(comp), set(EntryCompare(comp)) {}

  template <typename InputIt>
  ordered_multiset(InputIt first, InputIt last, const Compare& comp = Compare())
      : comp(comp), set(EntryCompare(comp)) {
    insert(first, last);
  }

  ordered_multiset(std::initializer_list<T> init,
                   const Compare& comp = Compare())
      : comp(comp), set(EntryCompare(comp)) {
    insert(init);
  }

  ordered_multiset& operator=(std::initializer_list<T> init) {
    clear();
    insert(init);
    return *this;
  }

  // イテレータ

  iterator begin() const { return Iterator(set.begin()); }
  iterator end() const { return Iterator(set.end()); }
  const_iterator cbegin() const { return begin(); }
  const_iterator cend() const { return end(); }
  reverse_iterator rbegin() const { return reverse_iterator(end()); }
  reverse_iterator rend() const { return reverse_iterator(begin()); }
  const_reverse_iterator crbegin() const { return rbegin(); }
  const_reverse_iterator crend() const { return rend(); }

  // 容量

  /// 集合が空か判定する
  bool empty() const { return set.empty(); }

  /// 重複を含む全要素数を返す
  size_type size() const { return set.size(); }

  // 変更

  /// 全要素を削除する
  void clear() {
    set.clear();
    next_id = 1;
  }

  /**
   * @brief 要素 x を挿入し、挿入位置のイテレータを返す
   *
   * ```cpp
   * auto it = ms.insert(42);
   * ```
   */
  iterator insert(const T& x) {
    return Iterator(set.insert(Entry{x, next_id++}).first);
  }

  /// 範囲 [first, last) の要素を挿入する
  template <typename InputIt>
  void insert(InputIt first, InputIt last) {
    for (; first != last; ++first) insert(*first);
  }

  /// 初期化子リストの要素を挿入する
  void insert(std::initializer_list<T> init) {
    insert(init.begin(), init.end());
  }

  /// 引数から要素を構築して挿入し、挿入位置のイテレータを返す
  template <typename... Args>
  iterator emplace(Args&&... args) {
    return insert(T(std::forward<Args>(args)...));
  }

  /// イテレータ pos が指す1要素を削除し、次の要素へのイテレータを返す
  iterator erase(iterator pos) { return Iterator(set.erase(pos.it)); }

  /// 範囲 [first, last) の要素を削除し、last を返す
  iterator erase(iterator first, iterator last) {
    return Iterator(set.erase(first.it, last.it));
  }

  /**
   * @brief 値 x と等価な要素をすべて削除し、削除した個数を返す
   * @note  std::multiset::erase(x) と同じ仕様。1つだけ削除したい場合は
   *        erase_one(x) または erase(find(x)) を使用すること。
   *
   * ```cpp
   * auto removed = ms.erase(20);
   * ```
   */
  size_type erase(const T& x) {
    auto [first, last] = equal_range(x);
    size_type removed = 0;
    while (first != last) {
      first = erase(first);
      ++removed;
    }
    return removed;
  }

  /**
   * @brief 値 x と等価な要素を1つだけ削除する
   * @note  削除できた場合は true、存在しない場合は false を返す。計算量 O(log N)。
   *
   * ```cpp
   * bool ok = ms.erase_one(20);
   * ```
   */
  bool erase_one(const T& x) {
    auto it = find(x);
    if (it == end()) return false;
    erase(it);
    return true;
  }

  /// 他の ordered_multiset と内容を交換する
  void swap(ordered_multiset& other) {
    std::swap(comp, other.comp);
    set.swap(other.set);
    std::swap(next_id, other.next_id);
  }

  // 検索

  /// 値 x と等価な要素の個数を O(log N) で返す
  size_type count(const T& x) const {
    auto first = lower_bound(x);
    if (first == end() || comp(x, *first)) return 0;
    return static_cast<size_type>(upper_bound(x) - first);
  }

  /// 値 x が集合に含まれているか判定する
  bool contains(const T& x) const { return find(x) != end(); }

  /// 値 x と等価な最初の要素へのイテレータを返す（なければ end()）
  iterator find(const T& x) const {
    auto it = lower_bound(x);
    if (it != end() && !comp(x, *it)) return it;
    return end();
  }

  /// x 以上の最小要素へのイテレータを返す
  iterator lower_bound(const T& x) const {
    return Iterator(set.lower_bound(Entry{x, kMinId}));
  }

  /// x より大きい最小要素へのイテレータを返す
  iterator upper_bound(const T& x) const {
    return Iterator(set.lower_bound(Entry{x, kMaxId}));
  }

  /// {lower_bound(x), upper_bound(x)} を返す
  std::pair<iterator, iterator> equal_range(const T& x) const {
    return {lower_bound(x), upper_bound(x)};
  }

  /**
   * @brief 重複を含めて 0-indexed で i 番目の要素を取得する
   * @note  計算量 O(log N)。0 <= i < size() であること。
   *
   * ```cpp
   * int v = ms.get(0);  // 最小要素
   * ```
   */
  const T& get(size_type i) const { return set.get(i).value; }

  // コンテナ同士の比較（C++20: ==, !=, <, <=, >, >=, <=>）

  friend bool operator==(const ordered_multiset& lhs,
                         const ordered_multiset& rhs)
    requires requires(const T& a, const T& b) {
      { a == b } -> std::convertible_to<bool>;
    }
  {
    return lhs.size() == rhs.size() &&
           std::equal(lhs.begin(), lhs.end(), rhs.begin());
  }

  friend auto operator<=>(const ordered_multiset& lhs,
                          const ordered_multiset& rhs)
    requires std::three_way_comparable<T> ||
             requires(const T& a, const T& b) {
               { a < b } -> std::convertible_to<bool>;
             }
  {
    return std::lexicographical_compare_three_way(
        lhs.begin(), lhs.end(), rhs.begin(), rhs.end(),
        [](const T& a, const T& b) {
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

#endif  // ORDERED_MULTISET_HPP
