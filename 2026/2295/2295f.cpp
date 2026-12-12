/*!
 * author: manhhomienbienthuy
 * created: 2026-12-12T13:27:48+00:00
 * https://codeforces.com/contest/2295/problem/F
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, m, S;
    cin >> n >> m >> S;
    S--;

    vector<int64_t> h(n);
    for (auto& x : h) cin >> x;

    vector<vector<int>> g(n);

    for (int i = 0; i < m; i++) {
      int u, v;
      cin >> u >> v;
      u--;
      v--;

      g[u].push_back(v);
      g[v].push_back(u);
    }

    for (auto& adj : g) {
      sort(adj.begin(), adj.end(), [&](int a, int b) { return h[a] < h[b]; });
    }

    vector<int> ans(n, -1), ptr(n);
    queue<int> q;

    ans[S] = 0;
    q.push(S);

    while (!q.empty()) {
      int u = q.front();
      q.pop();

      for (int v : g[u]) {
        if (h[u] < h[v]) continue;

        if (ans[v] == -1) {
          ans[v] = ans[u] + 1;
          q.push(v);
        }

        int64_t lim = 2 * h[u] - h[v];

        while (ptr[v] < (int)g[v].size()) {
          int z = g[v][ptr[v]];

          if (h[z] > lim) break;

          ptr[v]++;

          if (ans[z] == -1) {
            ans[z] = ans[u] + 1;
            q.push(z);
          }
        }
      }
    }

    for (int x : ans) cout << x << ' ';
    cout << '\n';
  }

  return 0;
}
