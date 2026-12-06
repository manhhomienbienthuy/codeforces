/*!
 * author: manhhomienbienthuy
 * created: 2026-12-05T15:02:21+00:00
 * https://codeforces.com/contest/2294/problem/D
 */

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1 << 7;
const int MASK = MAX - 1;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<int> cnt(MAX);
    for (int i = 0, x; i < n; i++) {
      cin >> x;
      cnt[x]++;
    }

    vector<int> dp(MAX * MAX, INT_MAX), act = {0};
    dp[0] = 0;

    for (int x = 0; x < MAX; x++) {
      if (!cnt[x]) continue;

      vector<int> ndp(MAX * MAX, INT_MAX), nact;

      for (int st : act) {
        int l = st >> 7;
        int r = st & MASK;
        int cur = dp[st];

        int ns = (l << 7) | (r | x);
        if (ndp[ns] == INT_MAX) nact.push_back(ns);
        ndp[ns] = min(ndp[ns], cur);

        ns = ((l | x) << 7) | r;
        if (ndp[ns] == INT_MAX) nact.push_back(ns);
        ndp[ns] = min(ndp[ns], cur + cnt[x]);

        if (cnt[x] >= 2) {
          ns = ((l | x) << 7) | (r | x);
          if (ndp[ns] == INT_MAX) nact.push_back(ns);
          ndp[ns] = min(ndp[ns], cur + 1);
        }
      }

      dp.swap(ndp);
      act.swap(nact);
    }

    int mn = n;

    for (int st : act) {
      int l = st >> 7, r = st & MASK;
      if (l > r) {
        mn = min(mn, dp[st]);
      }
    }

    cout << n - mn << '\n';
  }

  return 0;
}
