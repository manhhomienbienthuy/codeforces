/*!
 * author: manhhomienbienthuy
 * created: 2026-12-11T01:04:13+00:00
 * https://codeforces.com/gym/106881/problem/F
 */

#include <bits/stdc++.h>
using namespace std;

struct evt {
  int x, y, a, b;
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<int> x(n), y(n);
  for (int i = 0; i < n; i++) {
    cin >> x[i] >> y[i];
  }

  vector<evt> es;
  es.reserve(1LL * n * (n - 1) / 2);

  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      int dx = x[i] - x[j], dy = y[i] - y[j], ux = -dy, uy = dx;

      if (uy < 0 || (uy == 0 && ux < 0)) {
        ux = -ux;
        uy = -uy;
      }

      if (uy == 0) continue;

      es.push_back({ux, uy, i, j});
    }
  }

  sort(es.begin(), es.end(), [](const evt& a, const evt& b) {
    return 1LL * a.x * b.y > 1LL * a.y * b.x;
  });

  vector<int> ord(n), pos(n);
  iota(ord.begin(), ord.end(), 0);

  sort(ord.begin(), ord.end(), [&](int a, int b) {
    return (x[a] < x[b]) || (x[a] == x[b] && y[a] < y[b]);
  });

  for (int i = 0; i < n; i++) pos[ord[i]] = i;

  const long double pi = acosl(-1.0L);

  int med = ord[n / 2];
  long double ans = 0, prev = 0;

  for (int l = 0; l < (int)es.size();) {
    int r;
    for (r = l + 1; r < (int)es.size() &&
                    1LL * es[l].x * es[r].y == 1LL * es[l].y * es[r].x;
         r++);

    long double ang = atan2l((long double)es[l].y, (long double)es[l].x),
                len = hypotl((long double)x[med], (long double)y[med]);

    ans += (ang - prev) * len;

    for (int i = l; i < r; i++) {
      int a = es[i].a, b = es[i].b, pa = pos[a], pb = pos[b];

      swap(ord[pa], ord[pb]);
      swap(pos[a], pos[b]);
    }

    med = ord[n / 2];
    prev = ang;
    l = r;
  }

  long double len = hypotl((long double)x[med], (long double)y[med]);

  ans += (pi - prev) * len;

  cout << fixed << setprecision(10) << ans << '\n';

  return 0;
}
