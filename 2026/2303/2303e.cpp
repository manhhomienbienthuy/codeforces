/*!
 * author: manhhomienbienthuy
 * created: 2026-12-24T10:13:11+00:00
 * https://codeforces.com/contest/2303/problem/E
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

    vector<int> c(n);
    for (int& x : c) cin >> x;

    vector<vector<int>> g(n);

    for (int i = 0; i < n - 1; i++) {
      int u, v;
      cin >> u >> v;

      u--;
      v--;

      g[u].push_back(v);
      g[v].push_back(u);
    }

    int mx = ranges::max(c), rt = -1;

    for (int i = 0; i < n; i++) {
      if (c[i] == mx && (rt == -1 || g[i].size() <= 1)) {
        rt = i;
      }
    }

    vector<int> par(n, -1), ord;
    ord.reserve(n);

    par[rt] = rt;
    ord.push_back(rt);

    bool ok = true;
    int cnt = 0;

    for (int i = 0; i < (int)ord.size(); i++) {
      int v = ord[i];

      for (int u : g[v]) {
        if (u == par[v]) continue;

        par[u] = v;
        ord.push_back(u);

        int d = c[v] - c[u];

        if (d < 0 || d > 1) ok = false;
        if (d == 1) cnt++;

        if (g[u].size() == 1 && d != 1) {
          ok = false;
          break;
        }
      }

      if (!ok) break;
    }

    if (cnt != mx - 1) ok = false;

    if (!ok) {
      cout << -1 << '\n';
      continue;
    }

    vector<int> a(n);
    int cur = 1;

    for (int v : ord) {
      if (v != rt && c[par[v]] == c[v]) {
        a[v] = cur++;
      }
    }

    for (int i = n - 1; i >= 0; i--) {
      int v = ord[i];

      if (v != rt && c[par[v]] == c[v] + 1) {
        a[v] = cur++;
      }
    }

    a[rt] = cur++;

    for (int x : a) cout << x << ' ';
    cout << '\n';
  }

  return 0;
}
