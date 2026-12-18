/*!
 * author: manhhomienbienthuy
 * created: 2026-12-18T05:47:43+00:00
 * https://codeforces.com/contest/2296/problem/I
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;

  vector<string> a(n);
  for (auto& s : a) cin >> s;

  vector<vector<int>> dots(m);

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (a[i][j] == '.') dots[j].push_back(i);
    }
  }

  auto check = [&](int k) -> bool {
    if (k == 0) return true;

    vector<int> lo(m), hi(m), obs(m);

    for (int i = 0; i < k; i++) {
      for (int j = 0; j < m; j++) {
        obs[j] += (a[i][j] == 'X');
      }
    }

    for (int top = 0; top + k <= n; top++) {
      int bot = top + k - 1;

      if (top > 0) {
        for (int j = 0; j < m; j++) {
          obs[j] -= (a[top - 1][j] == 'X');
          obs[j] += (a[bot][j] == 'X');
        }
      }

      int left = 0, prev = -1, prev_mx = -1;

      for (int j = 0; j < m; j++) {
        if (obs[j]) {
          left = j + 1;
          prev = -1;
          continue;
        }

        const auto& d = dots[j];

        while (lo[j] < (int)d.size() && d[lo[j]] < top) {
          lo[j]++;
        }

        while (hi[j] < (int)d.size() && d[hi[j]] <= bot) {
          hi[j]++;
        }

        if (lo[j] < hi[j]) {
          int mn = d[lo[j]], mx = d[hi[j] - 1];

          if (prev >= left && prev_mx > mn) {
            left = prev + 1;
          }

          prev = j;
          prev_mx = mx;
        }

        if (j - left + 1 >= k) {
          return true;
        }
      }
    }

    return false;
  };

  int lo = 0, hi = min(n, m);

  while (lo <= hi) {
    int mid = (lo + hi) >> 1;

    if (check(mid)) {
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }

  cout << hi << '\n';

  return 0;
}
