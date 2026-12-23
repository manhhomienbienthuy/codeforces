/*!
 * author: manhhomienbienthuy
 * created: 2026-12-23T01:49:53+00:00
 * https://codeforces.com/contest/2303/problem/D1
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e6;

struct seg_tree {
  int n;
  vector<int> st;

  seg_tree(int n) : n(n), st(4 * n, INF) {}

  void update(int v, int l, int r, int pos, int val) {
    if (l == r) {
      st[v] = val;
      return;
    }

    int m = (l + r) >> 1;
    if (pos <= m)
      update(v << 1, l, m, pos, val);
    else
      update(v << 1 | 1, m + 1, r, pos, val);

    st[v] = min(st[v << 1], st[v << 1 | 1]);
  }

  void update(int p, int val) { update(1, 0, n - 1, p, val); }

  int query(int v, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return INF;
    if (ql <= l && r <= qr) return st[v];

    int m = (l + r) >> 1;
    return min(query(v << 1, l, m, ql, qr),
               query(v << 1 | 1, m + 1, r, ql, qr));
  }

  int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<int> v(n);
    for (int i = 0; i < n; i++) {
      int x, h;
      cin >> x >> h;
      v[i] = x + h;
    }

    vector<int> vals = v;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    int m = (int)vals.size();

    auto gid = [&](int x) {
      return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    };

    seg_tree st(m);
    st.update(gid(v[0]), 0);

    int ans = INF;

    for (int i = 0; i < n; i++) {
      int id0 = gid(v[i]), id1 = gid(v[i] - 1);
      int d = min(st.query(id0, m - 1), st.query(id1, id0) + 1);
      if (i == n - 1)
        ans = d;
      else
        st.update(id0, d);
    }

    cout << (ans == INF ? -1 : ans) << '\n';
  }

  return 0;
}
