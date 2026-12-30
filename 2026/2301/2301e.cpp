/*!
 * author: manhhomienbienthuy
 * created: 2026-12-30T01:08:26+00:00
 * https://codeforces.com/contest/2301/problem/E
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

    vector<int64_t> a(n);
    for (int64_t& x : a) cin >> x;

    int64_t mx = ranges::max(a);

    vector<vector<int>> g(n);

    for (int i = 0; i < m; i++) {
      int u, v;
      cin >> u >> v;

      u--;
      v--;

      g[u].push_back(v);
      g[v].push_back(u);
    }

    vector<int64_t> dist(n, INT64_MAX);

    priority_queue<pair<int64_t, int>, vector<pair<int64_t, int>>, greater<>>
        pq;

    for (int i = 0; i < n; i++) {
      if (a[i] == mx) {
        dist[i] = 0;
        pq.push({0, i});
      }
    }

    while (!pq.empty()) {
      auto [d, v] = pq.top();
      pq.pop();

      if (d != dist[v]) continue;

      for (int u : g[v]) {
        int64_t nd = max(d + 1, mx - a[u]);

        if (nd < dist[u]) {
          dist[u] = nd;
          pq.push({nd, u});
        }
      }
    }

    cout << ranges::max(dist) << '\n';
  }

  return 0;
}
