/*!
 * author: manhhomienbienthuy
 * created: 2026-12-02T08:44:12+00:00
 * https://codeforces.com/gym/106864/problem/A
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;

  while (T--) {
    int n;
    int64_t H;
    cin >> n >> H;

    vector<int> t(n), len(n);
    vector<vector<int64_t>> pref(n);

    int sum_t = 0, mx_len = 0;
    int64_t sum_d = 0;

    for (int i = 0; i < n; i++) {
      cin >> t[i] >> len[i];

      sum_t += t[i];
      mx_len = max(mx_len, len[i]);

      pref[i].resize(len[i] + 1);

      for (int j = 0; j < len[i]; j++) {
        int64_t d;
        cin >> d;

        pref[i][j + 1] = min(H, pref[i][j] + d);
      }

      sum_d = min(H, sum_d + pref[i][len[i]]);
    }

    if (sum_d < H) {
      cout << -1 << '\n';
      continue;
    }

    int sz = 1 << n;
    vector<int> tsum(sz);

    for (int mask = 1; mask < sz; mask++) {
      int bit = __builtin_ctz(mask);
      int pmask = mask ^ (1 << bit);

      tsum[mask] = tsum[pmask] + t[bit];
    }

    auto check = [&](int x) {
      vector<int64_t> dp(sz, -1);
      dp[0] = 0;

      for (int mask = 0; mask < sz; mask++) {
        if (dp[mask] < 0) continue;
        if (dp[mask] >= H) return true;

        int st = tsum[mask];
        int rem = (sz - 1) ^ mask;

        while (rem) {
          int bit = __builtin_ctz(rem);
          rem ^= 1 << bit;

          int cnt = x - st + 1;
          cnt = max(cnt, 0);
          cnt = min(cnt, len[bit]);

          int nmask = mask | (1 << bit);
          int64_t nd = min(H, dp[mask] + pref[bit][cnt]);

          dp[nmask] = max(dp[nmask], nd);
        }
      }

      return false;
    };

    int lo = -1, hi = sum_t + mx_len;

    while (lo <= hi) {
      int mid = (lo + hi) / 2;

      if (check(mid))
        hi = mid - 1;
      else
        lo = mid + 1;
    }

    cout << lo << '\n';
  }

  return 0;
}
