/*!
 * author: manhhomienbienthuy
 * created: 2026-12-22T23:32:36+00:00
 * https://codeforces.com/contest/2303/problem/B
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
    string s;
    cin >> n >> k >> s;

    vector<int> pref(n + 1), suf(n + 1);

    for (int i = 0; i < n; i++) {
      pref[i + 1] = pref[i] + (s[i] == 'o');
    }

    for (int i = n - 1; i >= 0; i--) {
      suf[i] = suf[i + 1] + (s[i] == 'l');
    }

    int ans = 0;

    for (int i = 0; i + 1 < n; i++) {
      int cost = (s[i] != 'w') + (suf[i + 1] == 0);

      if (cost <= k) {
        int len = min(i, pref[i] + k - cost);
        if (len) ans = max(ans, len + 2);
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
