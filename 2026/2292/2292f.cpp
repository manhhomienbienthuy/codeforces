/*!
 * author: manhhomienbienthuy
 * created: 2026-11-27T16:35:42+00:00
 * https://codeforces.com/contest/2292/problem/F
 */

#include <bits/stdc++.h>
using namespace std;

struct dsu {
  vector<int> p, sz;

  dsu(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }

  int find(int v) {
    while (p[v] != v) v = p[v] = p[p[v]];
    return v;
  }

  bool unite(int a, int b) {
    a = find(a);
    b = find(b);

    if (a == b) return false;

    if (sz[a] < sz[b]) swap(a, b);

    p[b] = a;
    sz[a] += sz[b];

    return true;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, m;
    cin >> n >> m;

    int n2 = n << 1;

    vector<vector<int>> g(n2), rg(n2);
    dsu ds(n);

    for (int i = 0; i < m; i++) {
      int u, v, c;
      cin >> u >> v >> c;

      u--;
      v--;
      c--;

      ds.unite(u, v);

      int a = 2 * u + c, b = 2 * v + (c ^ 1);

      g[a].push_back(b);
      rg[b].push_back(a);

      a = 2 * v + c;
      b = 2 * u + (c ^ 1);

      g[a].push_back(b);
      rg[b].push_back(a);
    }

    vector<bool> vis(n2, false);
    vector<int> order;

    for (int s = 0; s < n2; s++) {
      if (vis[s]) continue;

      vis[s] = true;

      stack<pair<int, int>> st;
      st.push({s, 0});

      while (!st.empty()) {
        int v = st.top().first;
        int& i = st.top().second;

        if (i < (int)g[v].size()) {
          int u = g[v][i++];

          if (!vis[u]) {
            vis[u] = true;
            st.push({u, 0});
          }
        } else {
          order.push_back(v);
          st.pop();
        }
      }
    }

    vector<int> comp(n2, -1), comp_sz;

    for (int i = (int)order.size() - 1; i >= 0; i--) {
      if (comp[order[i]] != -1) continue;

      int cid = (int)comp_sz.size(), cur_sz = 0;

      stack<int> st;
      st.push(order[i]);
      comp[order[i]] = cid;

      while (!st.empty()) {
        int v = st.top();
        st.pop();

        cur_sz++;

        for (int u : rg[v]) {
          if (comp[u] == -1) {
            comp[u] = cid;
            st.push(u);
          }
        }
      }

      comp_sz.push_back(cur_sz);
    }

    vector<bool> good(n, false);

    for (int v = 0; v < n2; v++) {
      if (comp_sz[comp[v]] >= 2) {
        int root = ds.find(v / 2);
        good[root] = true;
      }
    }

    int ans = 0;
    for (int v = 0; v < n; v++) ans += (ds.find(v) == v && good[v]);

    cout << ans << '\n';
  }

  return 0;
}
