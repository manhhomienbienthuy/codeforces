/*!
 * author: manhhomienbienthuy
 * created: 2026-12-06T04:55:23+00:00
 * https://codeforces.com/contest/2294/problem/F
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, k;
    string c;

    cin >> n >> k >> c;

    vector<vector<int>> g(n);

    for (int i = 0; i < n - 1; i++) {
      int u, v;
      cin >> u >> v;
      u--;
      v--;

      g[u].push_back(v);
      g[v].push_back(u);
    }

    vector<int> par(n, -1), ord = {0};

    for (int i = 0; i < (int)ord.size(); i++) {
      int v = ord[i];

      for (int u : g[v]) {
        if (u == par[v]) continue;

        par[u] = v;
        ord.push_back(u);
      }
    }

    vector dp(n, vector<vector<int>>(2));
    vector<int> sz(n, 1);

    int ans = 1;

    for (int oi = n - 1; oi >= 0; oi--) {
      int v = ord[oi];

      dp[v][0] = vector<int>(k + 1, INT_MIN);
      dp[v][1] = vector<int>(k + 1, INT_MIN);
      dp[v][0][0] = 1;
      dp[v][1][0] = 1;

      for (int u : g[v]) {
        if (par[u] != v) continue;

        int xd = (c[v] - c[u] + 26) % 26, xu = (c[u] - c[v] + 26) % 26;

        int lv = min(k, 25 * (sz[v] - 1)), lt = min(k, 25 * (sz[u] - 1));

        vector ndp0 = dp[v][0], ndp1 = dp[v][1];

        for (int x = 0; x <= lv; x++) {
          if (dp[v][0][x] < 0 && dp[v][1][x] < 0) {
            continue;
          }

          for (int y = 0; y <= lt && x + y <= k; y++) {
            if (dp[u][0][y] >= 0 && x + y + xd <= k) {
              int z = x + y + xd;

              if (dp[v][0][x] >= 0) {
                ndp0[z] = max(ndp0[z], dp[v][0][x] + dp[u][0][y]);
              }

              if (dp[v][1][x] >= 0) {
                ndp1[z] = max(ndp1[z], dp[v][1][x] + dp[u][0][y]);
              }
            }

            if (dp[v][0][x] >= 0 && dp[u][1][y] >= 0 && x + y + xu <= k) {
              int z = x + y + xu;

              ndp1[z] = max(ndp1[z], dp[v][0][x] + dp[u][1][y]);
            }
          }
        }

        dp[v][0].swap(ndp0);
        dp[v][1].swap(ndp1);
        sz[v] += sz[u];
      }

      for (int x = 0; x <= k; x++) ans = max(ans, dp[v][1][x]);
    }

    cout << ans << '\n';
  }

  return 0;
}
