/*!
 * author: manhhomienbienthuy
 * created: 2026-12-05T16:01:55+00:00
 * https://codeforces.com/contest/2294/problem/E
 */

#include <bits/stdc++.h>
using namespace std;

struct lca_tree {
  int n, lg;
  vector<int> dep;
  vector<vector<int>> up, g;

  lca_tree(int n) : n(n) {
    lg = 1;

    while ((1 << lg) <= n) lg++;

    dep.assign(n, 0);
    up.assign(lg, vector<int>(n));
    g.assign(n, vector<int>());
  }

  void add_edge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
  }

  void build(int root = 0) {
    vector<int> stk = {root};
    up[0][root] = root;

    vector<bool> vis(n, false);
    vis[root] = true;

    while (!stk.empty()) {
      int v = stk.back();
      stk.pop_back();

      for (int k = 1; k < lg; k++) up[k][v] = up[k - 1][up[k - 1][v]];

      for (int to : g[v]) {
        if (!vis[to]) {
          vis[to] = true;
          dep[to] = dep[v] + 1;
          up[0][to] = v;
          stk.push_back(to);
        }
      }
    }
  }

  int kth(int v, int k) {
    for (int i = 0; i < lg; i++)
      if (k >> i & 1) v = up[i][v];
    return v;
  }

  int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);

    a = kth(a, dep[a] - dep[b]);

    if (a == b) return a;

    for (int i = lg - 1; i >= 0; i--)
      if (up[i][a] != up[i][b]) {
        a = up[i][a];
        b = up[i][b];
      }

    return up[0][a];
  }

  int dist(int a, int b) {
    int c = lca(a, b);
    return dep[a] + dep[b] - 2 * dep[c];
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, a, b;
    cin >> n >> a >> b;

    a--;
    b--;

    lca_tree tr(n);

    for (int i = 0; i < n - 1; i++) {
      int u, v;
      cin >> u >> v;

      u--;
      v--;
      tr.add_edge(u, v);
    }

    tr.build();

    auto path_kth = [&](int u, int v, int k) {
      int c = tr.lca(u, v), d = tr.dist(u, v), du = tr.dep[u] - tr.dep[c];
      return k <= du ? tr.kth(u, k) : tr.kth(v, d - k);
    };

    vector<int> near(n, -1);
    deque<int> dq;

    for (int v = 0; v < n; v++) {
      if ((int)tr.g[v].size() != 2) {
        near[v] = 0;
        dq.push_back(v);
      }
    }

    while (!dq.empty()) {
      int v = dq.front();
      dq.pop_front();

      for (int u : tr.g[v]) {
        if (near[u] != -1) continue;
        near[u] = near[v] + 1;
        dq.push_back(u);
      }
    }

    int d = tr.dist(a, b);

    if (!(d & 1)) {
      int mid = path_kth(a, b, d / 2);

      cout << d / 2 + near[mid] << '\n';
      continue;
    }

    int ans = n;

    for (int l = 0; l < n; l++) {
      if ((int)tr.g[l].size() != 1) continue;

      int da = tr.dist(a, l), db = tr.dist(b, l);
      int far = da < db ? b : a, rem = abs(da - db) - 1,
          mid = path_kth(l, far, rem / 2);

      ans = min(ans, (da + db + 1) / 2 + near[mid]);
    }

    cout << ans << '\n';
  }

  return 0;
}
