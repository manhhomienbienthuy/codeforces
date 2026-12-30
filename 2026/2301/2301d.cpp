/*!
 * author: manhhomienbienthuy
 * created: 2026-12-30T00:53:45+00:00
 * https://codeforces.com/contest/2301/problem/D
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, m;
    cin >> n >> m;

    vector<int64_t> a(n), b(m);

    for (int64_t& x : a) cin >> x;
    for (int64_t& x : b) cin >> x;

    sort(a.begin(), a.end(), greater<>());
    sort(b.begin(), b.end(), greater<>());

    vector<int64_t> pa(n + 1), pb(m + 1);

    for (int i = 0; i < n; i++) {
      pa[i + 1] = pa[i] + a[i];
    }

    for (int i = 0; i < m; i++) {
      pb[i + 1] = pb[i] + b[i];
    }

    int64_t ans = INT64_MIN;

    for (int q = 1; q <= min(n, m); q++) {
      ans = max(ans, 2 * pa[q - 1] + a[q - 1] + 2 * pb[q]);

      ans = max(ans, 2 * pb[q - 1] + b[q - 1] + 2 * pa[q]);

      if (q < n) {
        ans = max(ans, 2 * pa[q] + a[q] + 2 * pb[q]);
      }

      if (q < m) {
        ans = max(ans, 2 * pb[q] + b[q] + 2 * pa[q]);
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
