/*!
 * author: manhhomienbienthuy
 * created: 2026-12-22T06:17:45+00:00
 * https://codeforces.com/contest/2299/problem/J
 */

#include <bits/stdc++.h>
using namespace std;

struct model {
  string name;
  int lo, hi;
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<model> a(n);
    vector<int> lows(n), highs(n);

    for (int i = 0; i < n; i++) {
      int r, e;
      cin >> a[i].name >> r >> e;

      a[i].lo = r - e;
      a[i].hi = r + e;

      lows[i] = a[i].lo;
      highs[i] = a[i].hi;
    }

    sort(lows.begin(), lows.end());
    sort(highs.begin(), highs.end());

    sort(a.begin(), a.end(), [](auto& x, auto& y) { return x.name < y.name; });

    for (const auto& x : a) {
      int mx =
              1 + int(lows.end() - upper_bound(lows.begin(), lows.end(), x.hi)),
          mn = 1 +
               int(highs.end() - upper_bound(highs.begin(), highs.end(), x.lo));

      if (x.hi > x.lo) mn--;

      cout << x.name << ' ' << mx << ' ' << mn << '\n';
    }
  }

  return 0;
}
