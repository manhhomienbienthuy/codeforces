/*!
 * author: manhhomienbienthuy
 * created: 2026-12-25T00:32:00+00:00
 * https://codeforces.com/contest/2305/problem/D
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

    map<int64_t, int64_t> cnt;

    for (int i = 0; i < n; i++) {
      int x;
      cin >> x;
      cnt[x]++;
    }

    int64_t ans = 0;

    for (auto it = cnt.begin(); it != cnt.end(); it++) {
      auto [x, k] = *it;

      if (x == (1LL << 30)) {
        ans += k * (k - 1) / 2;
        break;
      }

      if (k > 1) {
        ans += k - 1;
        cnt[x + (x & -x)] += k - 1;
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
