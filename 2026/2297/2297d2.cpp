/*!
 * author: manhhomienbienthuy
 * created: 2026-12-16T02:42:52+00:00
 * https://codeforces.com/contest/2297/problem/D2
 */

#include <bits/stdc++.h>
using namespace std;

int64_t egcd(int64_t a, int64_t b, int64_t& x, int64_t& y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }

  int64_t x1, y1;
  int64_t g = egcd(b, a % b, x1, y1);

  x = y1;
  y = x1 - (a / b) * y1;

  return g;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, m;
    cin >> n >> m;

    vector<int64_t> a(n), d(n), c(n);

    int64_t sum = 0;

    for (auto& x : a) {
      cin >> x;
      sum += x;
    }

    int64_t mx = 1LL * n * (m - 1), g = gcd(n - 1, m);

    int64_t rem = (mx - sum) % g, ans = mx - rem;
    cout << ans << '\n';

    if (n == 1 || m == 1) {
      for (int i = 0; i < n; i++) cout << 0 << ' ';
      cout << '\n';
      continue;
    }

    int64_t sd = 0;

    for (int i = 0; i < n; i++) {
      int64_t b = m - 1 - (i == 0 ? rem : 0);

      d[i] = (b - a[i] + m) % m;
      sd += d[i];
    }

    int64_t mod = m / g, k = 0;

    if (mod > 1) {
      int64_t x, y;

      egcd((n - 1) / g, mod, x, y);

      int64_t inv = (x % mod + mod) % mod;

      k = (sd / g % mod) * inv % mod;
    }

    for (int i = 0; i < n; i++) {
      c[i] = (k - d[i] + m) % m;
      cout << c[i] << ' ';
    }
    cout << '\n';
  }

  return 0;
}
