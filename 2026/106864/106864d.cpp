/*!
 * author: manhhomienbienthuy
 * created: 2026-12-04T03:21:52+00:00
 * https://codeforces.com/gym/106864/problem/D
 */

#include <bits/stdc++.h>
using namespace std;

struct point {
  int64_t x, y, z;
};

point sub(const point& a, const point& b) {
  return {a.x - b.x, a.y - b.y, a.z - b.z};
}

point cross(const point& a, const point& b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

int64_t dot(const point& a, const point& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

bool zero(const point& a) { return a.x == 0 && a.y == 0 && a.z == 0; }

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<point> p(n), q(n), pts;

    for (int i = 0; i < n; i++) {
      cin >> p[i].x >> p[i].y >> p[i].z;
      cin >> q[i].x >> q[i].y >> q[i].z;

      pts.push_back(p[i]);
      pts.push_back(q[i]);
    }

    int sz = (int)pts.size(), ans = 0;

    for (int i = 0; i < sz; i++) {
      for (int j = i + 1; j < sz; j++) {
        for (int k = j + 1; k < sz; k++) {
          point ab = sub(pts[j], pts[i]), ac = sub(pts[k], pts[i]),
                norm = cross(ab, ac);

          if (zero(norm)) continue;

          int cur = 0;

          for (int s = 0; s < n; s++) {
            int64_t x = dot(norm, sub(p[s], pts[i])),
                    y = dot(norm, sub(q[s], pts[i]));

            if ((x <= 0 && y >= 0) || (x >= 0 && y <= 0)) {
              cur++;
            }
          }

          ans = max(ans, cur);
        }
      }
    }

    cout << (ans ? ans : n) << '\n';
  }

  return 0;
}
