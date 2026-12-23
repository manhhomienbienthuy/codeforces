/*!
 * author: manhhomienbienthuy
 * created: 2026-12-23T00:18:15+00:00
 * https://codeforces.com/contest/2303/problem/C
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

    vector<int64_t> a(n);
    for (auto& x : a) cin >> x;

    vector<vector<int64_t>> dp(2, vector<int64_t>(n + 1, INT64_MAX));
    dp[0][0] = 0;

    for (int i = 0; i < n; i++) {
      for (int st = 0; st < 2; st++) {
        int64_t cur = dp[st][i];

        if (cur == INT64_MAX) continue;

        int64_t add = 0;

        if (i > 0) {
          int last = st ? i - 2 : i - 1;
          add = abs(a[last] - a[i]);
        }

        dp[0][i + 1] = min(dp[0][i + 1], cur + add);

        if (i + 1 < n) {
          int64_t cost = abs(a[i] - a[i + 1]);

          if (i > 0) {
            int last = st ? i - 2 : i - 1;
            cost += abs(a[last] - a[i + 1]);
          }

          dp[1][i + 2] = min(dp[1][i + 2], cur + cost);
        }
      }
    }

    cout << min(dp[0][n], dp[1][n]) << '\n';
  }

  return 0;
}
