/*!
 * author: manhhomienbienthuy
 * created: 2026-12-02T04:41:22+00:00
 * https://codeforces.com/gym/106864/problem/I
 */

#include <bits/stdc++.h>
using namespace std;

struct fenwick {
  int n;
  vector<int64_t> bit;

  fenwick(int n) : n(n), bit(n + 1, 0) {}

  void add(int i, int64_t v) {
    for (i++; i <= n; i += i & -i) bit[i] += v;
  }

  int64_t sum(int i) {
    int64_t r = 0;
    for (i++; i > 0; i -= i & -i) r += bit[i];
    return r;
  }

  int64_t query(int l, int r) {
    if (l > r) return 0;
    return sum(r) - sum(l - 1);
  }

  int kth(int64_t k) {
    int pos = 0;

    int pw = 1;
    while ((pw << 1) <= n) pw <<= 1;

    for (; pw; pw >>= 1) {
      int nxt = pos + pw;

      if (nxt <= n && bit[nxt] < k) {
        k -= bit[nxt];
        pos = nxt;
      }
    }

    return pos;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;

  while (T--) {
    int n, k;
    cin >> n >> k;

    vector<pair<int, int>> a(n);

    for (auto& [l, r] : a) cin >> l >> r;

    sort(a.begin(), a.end(), [](const auto& x, const auto& y) {
      return (x.second < y.second) ||
             (x.second == y.second && x.first < y.first);
    });

    vector<int> ord(n);

    iota(ord.begin(), ord.end(), 0);

    sort(ord.begin(), ord.end(), [&](int x, int y) {
      return (a[x].first < a[y].first) || (a[x].first == a[y].first && x < y);
    });

    fenwick alive(n), ready(n);

    for (int i = 0; i < n; i++) alive.add(i, 1);

    vector<bool> gone(n, false);

    int ans = 0, ptr = 0, rem = n;

    while (rem > 0) {
      int first = alive.kth(1);
      int x = a[first].second;

      while (ptr < n && a[ord[ptr]].first <= x) {
        int id = ord[ptr];

        if (!gone[id]) ready.add(id, 1);

        ptr++;
      }

      ans++;

      for (int cnt = 0; cnt < k && ready.query(0, n - 1) > 0; cnt++) {
        int id = ready.kth(1);

        ready.add(id, -1);
        alive.add(id, -1);

        gone[id] = true;
        rem--;
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
