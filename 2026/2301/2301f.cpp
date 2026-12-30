/*!
 * author: manhhomienbienthuy
 * created: 2026-12-30T03:35:34+00:00
 * https://codeforces.com/contest/2301/problem/F
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, k, m;
    cin >> n >> k >> m;

    int64_t ways = 1;
    for (int j = 0; j < n; j++) {
      ways = ways * (m - j) % MOD;
    }

    vector<vector<int64_t>> dp(k + 1, vector<int64_t>(n + 1));
    dp[n][n] = ways;

    for (int i = n; i <= k; i++) {
      for (int r = n; r >= 1; r--) {
        int64_t val = dp[i][r];

        if (!val) continue;

        dp[i][r - 1] = (dp[i][r - 1] + val) % MOD;

        if (i < k) {
          dp[i + 1][r] = (dp[i + 1][r] + val * (m - r + 1)) % MOD;
        }
      }
    }

    cout << dp[k][0] << '\n';
  }

  return 0;
}
