/*!
 * author: manhhomienbienthuy
 * created: 2026-12-17T03:07:54+00:00
 * https://codeforces.com/contest/2296/problem/G
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<vector<int>> g(n);

    for (int i = 1; i < n; i++) {
      int u, v;
      cin >> u >> v;

      u--;
      v--;

      g[u].push_back(v);
      g[v].push_back(u);
    }

    vector<int> par(n, -1), ord;
    ord.push_back(0);

    for (int i = 0; i < (int)ord.size(); i++) {
      int v = ord[i];

      for (int u : g[v]) {
        if (u != par[v]) {
          par[u] = v;
          ord.push_back(u);
        }
      }
    }

    vector<int> sz(n, 1);
    int best = 1;

    for (int i = n - 1; i > 0; i--) {
      int v = ord[i];

      best = max(best, gcd(n, sz[v]));
      sz[par[v]] += sz[v];
    }

    vector<int> comp(n, 1);
    int64_t ans = 0;

    for (int i = n - 1; i > 0; i--) {
      int v = ord[i];

      if (sz[v] % best == 0) {
        comp[par[v]] += comp[v];
      } else {
        ans += 1LL * comp[v] * (comp[v] - 1) / 2;
      }
    }

    ans += 1LL * comp[0] * (comp[0] - 1) / 2;

    cout << ans << '\n';
  }

  return 0;
}
