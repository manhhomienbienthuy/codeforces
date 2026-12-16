/*!
 * author: manhhomienbienthuy
 * created: 2026-12-16T01:54:11+00:00
 * https://codeforces.com/contest/2297/problem/D1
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

    int64_t sum = 0;

    for (int i = 0; i < n; i++) {
      int x;
      cin >> x;
      sum += x;
    }

    int64_t mx = 1LL * n * (m - 1), g = gcd(n - 1, m);

    int64_t ans = mx - (mx - sum) % g;
    cout << ans << '\n';
  }

  return 0;
}
