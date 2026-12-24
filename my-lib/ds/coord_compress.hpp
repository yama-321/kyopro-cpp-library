#ifndef COORD_COMPRESS_HPP
#define COORD_COMPRESS_HPP

#include <algorithm>
#include <utility>
#include <vector>

/**
 * @brief 座標圧縮（値の昇順に 0-indexed の id を割り当てる）
 *
 * ```cpp
 * coord_compress<long long> cc({100, 5, 100, 30});
 * cc.add(10);
 * cc.init();
 * long long i = cc.id(30); // 2 (val -> id)
 * long long v = cc.val(2); // 30 (id -> val)
 * ```
 */
template <typename T = long long>
class coord_compress {
 private:
  bool initialized = false;
  std::vector<T> xs;

 public:
  coord_compress() = default;
  explicit coord_compress(std::vector<T> xs) : xs(std::move(xs)) {}

  /// 値 x を追加する
  void add(const T& x) {
    xs.push_back(x);
    initialized = false;
  }

  /// ソートと重複削除を行う（未呼び出しでも他メソッド実行時に自動で呼ばれる）
  void init() {
    if (initialized) return;
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    initialized = true;
  }

  /// val -> id（未登録の値は x 以上の最小要素の位置）
  long long id(const T& x) {
    init();
    return static_cast<long long>(std::lower_bound(xs.begin(), xs.end(), x) -
                                  xs.begin());
  }

  /// id -> val
  const T& val(long long i) {
    init();
    return xs[i];
  }

  long long operator()(const T& x) { return id(x); }
  const T& operator[](long long i) { return val(i); }

  /// 値 x が登録されているか判定する
  bool contains(const T& x) {
    init();
    return std::binary_search(xs.begin(), xs.end(), x);
  }

  /// 圧縮後の要素数を返す
  long long size() {
    init();
    return static_cast<long long>(xs.size());
  }

  /// 圧縮後のソート済み配列を返す
  const std::vector<T>& values() {
    init();
    return xs;
  }
};

#endif  // COORD_COMPRESS_HPP
