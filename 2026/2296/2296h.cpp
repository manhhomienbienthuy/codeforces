/*!
 * author: manhhomienbienthuy
 * created: 2026-12-17T13:10:59+00:00
 * https://codeforces.com/contest/2296/problem/H
 */

#include <bits/stdc++.h>
using namespace std;

struct pt {
  int64_t x, y;
  int id = -1;
};

int64_t cross(const pt& a, const pt& b) { return a.x * b.y - a.y * b.x; }

int half(const pt& a) { return (a.y > 0 || (a.y == 0 && a.x > 0)) ? 0 : 1; }

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    int m = 2 * n;

    vector<pt> p(m);

    for (auto& v : p) {
      cin >> v.x >> v.y;
    }

    vector<int> ids(m);
    iota(ids.begin(), ids.end(), 0);

    sort(ids.begin(), ids.end(), [&](int a, int b) {
      return (p[a].x < p[b].x) || (p[a].x == p[b].x && p[a].y < p[b].y);
    });

    vector<int> hull;

    for (int id : ids) {
      while (hull.size() >= 2) {
        int a = hull[hull.size() - 2];
        int b = hull.back();

        pt u = {p[b].x - p[a].x, p[b].y - p[a].y},
           v = {p[id].x - p[a].x, p[id].y - p[a].y};

        if (cross(u, v) > 0) break;

        hull.pop_back();
      }

      hull.push_back(id);
    }

    int low = (int)hull.size();

    for (int z = m - 2; z >= 0; z--) {
      int id = ids[z];

      while ((int)hull.size() > low) {
        int a = hull[hull.size() - 2], b = hull.back();

        pt u = {p[b].x - p[a].x, p[b].y - p[a].y},
           v = {p[id].x - p[a].x, p[id].y - p[a].y};

        if (cross(u, v) > 0) break;

        hull.pop_back();
      }

      hull.push_back(id);
    }

    vector<bool> on(m, false);

    for (int id : hull) {
      on[id] = true;
    }

    int64_t ans = 0;

    for (int i = 0; i < m; i++) {
      vector<pt> v;

      for (int j = 0; j < m; j++) {
        if (i == j) continue;

        v.push_back({p[j].x - p[i].x, p[j].y - p[i].y, j});
      }

      sort(v.begin(), v.end(), [](const pt& a, const pt& b) {
        int ha = half(a), hb = half(b);
        if (ha != hb) return ha < hb;
        return cross(a, b) > 0;
      });

      int k = m - 1;

      vector<pt> dup = v;
      v.insert(v.end(), dup.begin(), dup.end());

      int r = 1;

      for (int l = 0; l < k; l++) {
        for (r = max(r, l + 1); r < l + k && cross(v[l], v[r]) > 0; r++);

        int cnt = r - l - 1;
        if (!(cnt & 1) || !on[i] || !on[v[l].id]) {
          ans++;
        }
      }
    }

    cout << ans / 2 << '\n';
  }

  return 0;
}
