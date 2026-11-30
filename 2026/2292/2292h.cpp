/*!
 * author: manhhomienbienthuy
 * created: 2026-11-30T08:07:39+00:00
 * https://codeforces.com/contest/2292/problem/H
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, m;
    cin >> n >> m;

    vector<int> u(n - 1), v(n - 1);

    for (int i = 0; i < n - 1; i++) {
      cin >> u[i] >> v[i];
      u[i]--;
      v[i]--;
    }

    vector<int> e(m);
    for (int& x : e) {
      cin >> x;
      x--;
    }

    vector<int64_t> sz(n, 1), base(n - 1), pu(m), pv(m);

    for (int i = 0; i < m; i++) {
      int id = e[i], x = u[id], y = v[id];

      pu[i] = sz[x] - base[id];
      pv[i] = sz[y] - base[id];

      base[id] = sz[x] = sz[y] = sz[x] + sz[y] - base[id];
    }

    sz = vector<int64_t>(n, 1);
    base = vector<int64_t>(n - 1, 0);

    vector<int64_t> ans(m);

    for (int i = m - 1; i >= 0; i--) {
      int id = e[i], x = u[id], y = v[id];

      int64_t su = sz[x] - base[id], sv = sz[y] - base[id];

      ans[i] = pu[i] * sv + pv[i] * su;

      base[id] = sz[x] = sz[y] = sz[x] + sz[y] - base[id];
    }

    for (auto x : ans) cout << x << ' ';
    cout << '\n';
  }

  return 0;
}
