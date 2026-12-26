/*!
 * author: manhhomienbienthuy
 * created: 2026-12-25T04:47:16+00:00
 * https://codeforces.com/contest/2305/problem/F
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

    vector<int> a(n);
    for (int& x : a) cin >> x;

    int ans = 0, last = -1, end = INT_MAX;

    for (int i = 0; i < n; i++) {
      end = min(end, max(i, last + a[i]));

      if (end == i) {
        ans++;
        last = i;
        end = INT_MAX;
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
