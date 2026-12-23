struct WarshallFloyd {
  // 前提: LINF は 1LL << 60 程度（オーバーフロー対策）
  ll n;
  vec<vec<ll>> dp, pre;

  // [変更] 単位元・零元（最小閉路なら dp[i][i] = 0 を消す）
  WarshallFloyd(ll n) : n(n), dp(n, vec<ll>(n, LINF)), pre(n, vec<ll>(n)) {
    rep(i, n) {
      dp[i][i] = 0;
      rep(j, n) pre[i][j] = i;
    }
  }

  // [変更] 多重辺の扱い（上書き・加算など）
  void add_edge(ll u, ll v, ll c, bool directed = true) {
    chmin(dp[u][v], c);
    if (!directed) chmin(dp[v][u], c);
  }

  // 中継点 k のみで更新 O(N^2)（頂点解禁系はこれを直接呼ぶ）
  void update_k(ll k) {
    rep(i, n) {
      if (dp[i][k] == LINF) continue; // [変更] 零元判定
      rep(j, n) {
        if (dp[k][j] == LINF) continue;
        // [変更] 演算・遷移（min-max / 経路数など）
        if (chmin(dp[i][j], max(-LINF, dp[i][k] + dp[k][j]))) {
          pre[i][j] = pre[k][j];
        }
      }
    }
  }

  void build() {
    rep(k, n) update_k(k);
  }

  // build 後に辺を追加して差分更新 O(N^2)
  void update_edge(ll u, ll v, ll c, bool directed = true) {
    auto apply = [&](ll a, ll b) {
      rep(i, n) {
        if (dp[i][a] == LINF) continue;
        rep(j, n) {
          if (dp[b][j] == LINF) continue;
          // [変更] 演算を変えたら update_k と揃える
          if (chmin(dp[i][j], max(-LINF, dp[i][a] + c + dp[b][j]))) {
            pre[i][j] = (b == j ? a : pre[b][j]);
          }
        }
      }
    };
    apply(u, v);
    if (!directed) apply(v, u);
  }

  bool has_neg_cycle() const {
    rep(i, n) if (dp[i][i] < 0) return true;
    return false;
  }

  bool has_neg_cycle(ll s, ll t) const {
    rep(k, n) {
      if (dp[s][k] != LINF && dp[k][t] != LINF && dp[k][k] < 0) return true;
    }
    return false;
  }

  // [注意] 別演算や閉路復元(s == t)では負閉路判定・終了条件を調整
  vec<ll> get_path(ll s, ll t) const {
    if (dp[s][t] == LINF || has_neg_cycle(s, t)) return {};
    vec<ll> path;
    for (ll cur = t; ; cur = pre[s][cur]) {
      path.push_back(cur);
      if (cur == s) break;
    }
    reverse(all(path));
    return path;
  }
};
