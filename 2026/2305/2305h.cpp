/*!
 * author: manhhomienbienthuy
 * created: 2026-12-28T02:52:16+00:00
 * https://codeforces.com/contest/2305/problem/H
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, k;
    cin >> n >> k;

    int m = 1 << k;

    vector<int> a(n), fa(m), fb(m), fu(m);

    for (int& x : a) {
      cin >> x;
      fa[x]++;
    }

    for (int i = 0; i < n; i++) {
      int b;
      cin >> b;

      fb[b]++;
      fu[a[i] | b]++;
    }

    for (int bit = 0; bit < k; bit++) {
      for (int mask = 0; mask < m; mask++) {
        if (mask & (1 << bit)) {
          int prev = mask ^ (1 << bit);

          fa[mask] += fa[prev];
          fb[mask] += fb[prev];
          fu[mask] += fu[prev];
        }
      }
    }

    vector<int64_t> dp(m, INT64_MAX);
    dp[0] = 0;

    for (int mask = 1; mask < m; mask++) {
      for (int bits = mask; bits; bits &= bits - 1) {
        int bit = bits & -bits, prev = mask ^ bit;

        int cnt = fa[prev] + fb[prev] - fu[prev];
        dp[mask] = min(dp[mask], dp[prev] + n - cnt);
      }
    }

    cout << dp[m - 1] << '\n';
  }

  return 0;
}
