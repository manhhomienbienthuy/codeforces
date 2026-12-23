/*!
 * author: manhhomienbienthuy
 * created: 2026-12-23T03:20:19+00:00
 * https://codeforces.com/contest/2303/problem/D2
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

    vector<int> v(n);
    for (int i = 0; i < n; i++) {
      int x, h;
      cin >> x >> h;
      v[i] = x + h;
    }

    if (v[n - 1] <= v[0] + 1) {
      cout << max(0, v[n - 1] - v[0]) << '\n';
      continue;
    }

    int len = v[n - 1] - v[0];

    if (1LL * (len - 1) * (k + 1) > n - 2) {
      cout << -1 << '\n';
      continue;
    }

    vector<int> cnt(len);

    for (int i = 1; i < n - 1; i++) {
      if (v[i] <= v[0] || v[i] >= v[n - 1]) continue;

      int x = v[i] - v[0];

      if (x == 1 || cnt[x - 1] > 0) {
        cnt[x - 1]--;
        cnt[x]++;
      }
    }

    cout << (cnt[len - 1] > k ? v[n - 1] - v[0] : -1) << '\n';
  }

  return 0;
}
