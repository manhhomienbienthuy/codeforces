/*!
 * author: manhhomienbienthuy
 * created: 2026-12-28T00:57:19+00:00
 * https://codeforces.com/contest/2305/problem/G2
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

    vector<int> a(n), deg(n), alive(n, 1);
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

    int sz = n;

    while (!q.empty()) {
      int v = q.front();
      q.pop();

      if (deg[v] != 1) continue;

      int u = -1;

      for (int w : g[v]) {
        if (alive[w]) {
          u = w;
          break;
        }
      }

      if (u == -1 || a[v] >= a[u]) continue;

      alive[v] = 0;
      deg[v] = 0;
      deg[u]--;
      sz--;

      if (deg[u] == 1) q.push(u);
    }

    vector<int> dist(n, -1);

    for (int i = 0; i < n; i++) {
      if (alive[i]) {
        dist[i] = 0;
        q.push(i);
      }
    }

    while (!q.empty()) {
      int v = q.front();
      q.pop();

      for (int u : g[v]) {
        if (dist[u] == -1) {
          dist[u] = dist[v] + 1;
          q.push(u);
        }
      }
    }

    for (int i = 0; i < n; i++) cout << sz + dist[i] << ' ';
    cout << '\n';
  }

  return 0;
}
