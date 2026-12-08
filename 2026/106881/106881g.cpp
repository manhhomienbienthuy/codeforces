/*!
 * author: manhhomienbienthuy
 * created: 2026-12-07T11:19:13+00:00
 * https://codeforces.com/gym/106881/problem/G
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, t;
  cin >> n >> t;

  int mn = 0, mx = 0, ans = 0;

  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;

    mn = min(mn, x);
    mx = max(mx, x);

    if (2LL * (mx - mn) <= t) {
      ans = i + 1;
    }
  }

  cout << ans << '\n';

  return 0;
}
