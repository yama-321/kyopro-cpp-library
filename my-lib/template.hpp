#ifndef MY_LIB_TEMPLATE_HPP
#define MY_LIB_TEMPLATE_HPP

// インクルード
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;

// 型エイリアス
using ll = long long;
using ld = long double;
using int128 = __int128_t;
template <typename T>
using vec = vector<T>;
using mint998 = modint998244353;
using mint107 = modint1000000007;
template <class T, class Compare = less<T>>
using pq_max = priority_queue<T, vector<T>, Compare>;
template <class T, class Compare = greater<T>>
using pq_min = priority_queue<T, vector<T>, Compare>;

// 定数
constexpr ll INF = 1LL << 30;
constexpr ll LINF = 1LL << 60;

// 関数形式マクロ
#define rep1(i, n) for (ll i = 0; i < (ll)(n); ++i)
#define rep2(i, a, b) for (ll i = (ll)(a); i < (ll)(b); ++i)
#define GET_REP(_1, _2, _3, NAME, ...) NAME
#define rep(...) GET_REP(__VA_ARGS__, rep2, rep1, 0, )(__VA_ARGS__)
#define rrep1(i, n) for (ll i = (ll)(n) - 1; i >= 0; --i)
#define rrep2(i, a, b) for (ll i = (ll)(b) - 1; i >= (ll)(a); --i)
#define GET_RREP(_1, _2, _3, NAME, ...) NAME
#define rrep(...) GET_RREP(__VA_ARGS__, rrep2, rrep1, 0, )(__VA_ARGS__)
#define all(v) (v).begin(), (v).end()
#define rall(x) (x).rbegin(), (x).rend()
#define self(f) this auto&& f

// テンプレート関数
template <class T>
T floor_div(T a, T b) {
  return a / b - ((a ^ b) < 0 && a % b != 0);
}
template <class T>
T ceil_div(T a, T b) {
  return a / b + ((a ^ b) > 0 && a % b != 0);
}
template <class T = bool>
inline void Yes(T b = true) {
  cout << (b ? "Yes\n" : "No\n");
}
inline void No() { cout << "No\n"; }
template <class T>
inline bool chmin(T& a, T b) {
  if (a > b) {
    a = b;
    return true;
  }
  return false;
}
template <class T>
inline bool chmax(T& a, T b) {
  if (a < b) {
    a = b;
    return true;
  }
  return false;
}
template <class T>
inline ll len(const T& x) {
  return (ll)x.size();
}

template <class H, class... T>
void print(const H& h, const T&... t) {
  cout << h;
  ((cout << ' ' << t), ...);
  cout << '\n';
}
inline void print() { cout << '\n'; }
template <class H, class... T>
void print_flush(const H& h, const T&... t) {
  cout << h;
  ((cout << ' ' << t), ...);
  cout << endl;
}
inline void print_flush() { cout << endl; }
template <class... A>
void print_sp(const A&... a) {
  ((cout << a << ' '), ...);
}
inline void print_sp() { cout << ' '; }
template <class H, class... T>
void print_nn(const H& h, const T&... t) {
  cout << h;
  ((cout << ' ' << t), ...);
}
template <class... A>
void put(const A&... a) {
  (cout << ... << a);
}

#endif  // MY_LIB_TEMPLATE_HPP