/*!
 * author: manhhomienbienthuy
 * created: 2026-12-26T15:04:49+00:00
 * https://codeforces.com/contest/2300/problem/C
 */

#include <bits/stdc++.h>
using namespace std;

struct seg_tree {
  int n;
  vector<pair<int, int>> st;

  seg_tree(int n) : n(n), st(4 * n, {INT_MAX, INT_MIN}) {}

  void update(int v, int l, int r, int pos, int val) {
    if (l == r) {
      st[v] = {val, val};
      return;
    }

    int m = (l + r) >> 1;
    if (pos <= m)
      update(v << 1, l, m, pos, val);
    else
      update(v << 1 | 1, m + 1, r, pos, val);

    st[v].first = min(st[v << 1].first, st[v << 1 | 1].first);
    st[v].second = max(st[v << 1].second, st[v << 1 | 1].second);
  }

  void update(int p, int val) { update(1, 0, n - 1, p, val); }

  int query(int v, int l, int r, int x, bool gt) {
    if (gt && st[v].second < x) return -1;
    if (!gt && st[v].first > x) return -1;
    if (l == r) return l;

    int m = (l + r) >> 1, res = query(v << 1, l, m, x, gt);

    if (res != -1) return res;

    return query(v << 1 | 1, m + 1, r, x, gt);
  }

  int query(int x, bool gt) { return query(1, 0, n - 1, x, gt); }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    seg_tree st(n);

    for (int i = 0; i < n; i++) {
      cin >> a[i];
      st.update(i, a[i]);
    }

    while (q--) {
      int c;
      cin >> c;

      if (c == 1) {
        int p, v;
        cin >> p >> v;
        p--;

        a[p] = v;
        st.update(p, v);
      } else {
        int x;
        cin >> x;

        if (a[0] == x) {
          cout << 1 << '\n';
          continue;
        }

        int p = st.query(x, a[0] < x);
        cout << p << '\n';
      }
    }
  }

  return 0;
}
