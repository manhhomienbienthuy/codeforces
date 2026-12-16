/*!
 * author: manhhomienbienthuy
 * created: 2026-12-15T23:39:07+00:00
 * https://codeforces.com/contest/2297/problem/A
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, x;
    cin >> n >> x;

    vector<int> a(n);
    for (int& y : a) cin >> y;

    int pref = 0, sum = 0, ans = x;

    for (int i = 0; i < n; i++) {
      pref = max(pref, a[i]);
      sum += pref;
      ans = max(ans, sum) + max(pref, x);
      cout << ans << ' ';
    }

    cout << '\n';
  }

  return 0;
}
