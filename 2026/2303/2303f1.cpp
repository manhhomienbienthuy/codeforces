/*!
 * author: manhhomienbienthuy
 * created: 2026-12-23T09:03:53+00:00
 * https://codeforces.com/contest/2303/problem/F1
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    for (int i = 0, x; i < n; i++) cin >> x;

    vector<int64_t> q(n);
    bool ok = true;

    for (int i = 0; i < n - 2; i++) {
      int64_t b;
      cin >> b;

      if (abs(b) > 2LL * (n - 1)) ok = false;

      if (ok) {
        q[i + 2] = 2 * q[i + 1] - q[i] + b;
      }
    }

    if (!ok) {
      cout << -1 << '\n';
      continue;
    }

    int64_t mid = -q[n - 1] / (n - 1);

    vector<int> ans(n);
    ok = false;

    for (int64_t d = mid - 1; d <= mid + 1 && !ok; d++) {
      int64_t mn = INT64_MAX, mx = INT64_MIN;

      for (int i = 0; i < n; i++) {
        int64_t x = q[i] + 1LL * i * d;

        mn = min(mn, x);
        mx = max(mx, x);
      }

      if (mx - mn != n - 1) continue;

      vector<bool> seen(n + 1);
      bool valid = true;

      for (int i = 0; i < n; i++) {
        int64_t x = q[i] + 1LL * i * d - mn + 1;

        if (x < 1 || x > n || seen[int(x)]) {
          valid = false;
          break;
        }

        seen[int(x)] = true;
        ans[i] = int(x);
      }

      ok = valid;
    }

    if (!ok) {
      cout << -1 << '\n';
    } else {
      for (int x : ans) cout << x << ' ';
      cout << '\n';
    }
  }

  return 0;
}
