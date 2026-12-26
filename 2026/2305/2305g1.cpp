/*!
 * author: manhhomienbienthuy
 * created: 2026-12-26T05:11:47+00:00
 * https://codeforces.com/contest/2305/problem/G1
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

    vector<int> a(n), deg(n);
    for (int& x : a) cin >> x;

    vector<vector<int>> g(n);

    for (int i = 0; i < n - 1; i++) {
      int u, v;
      cin >> u >> v;

      u--;
      v--;

      g[u].push_back(v);
      g[v].push_back(u);

      deg[u]++;
      deg[v]++;
    }

    queue<int> q;

    for (int i = 0; i < n; i++) {
      if (deg[i] == 1) q.push(i);
    }

    int ans = n;

    while (!q.empty()) {
      int v = q.front();
      q.pop();

      if (deg[v] != 1) continue;

      int u = -1;

      for (int w : g[v]) {
        if (deg[w] > 0) {
          u = w;
          break;
        }
      }

      if (u == -1 || a[v] >= a[u]) continue;

      deg[v] = 0;
      deg[u]--;
      ans--;

      if (deg[u] == 1) q.push(u);
    }

    cout << ans << '\n';
  }

  return 0;
}
