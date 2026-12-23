/*!
 * author: manhhomienbienthuy
 * created: 2026-12-22T23:27:04+00:00
 * https://codeforces.com/contest/2303/problem/A
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    string s;
    cin >> s;

    int n = (int)s.size();

    if (s[n - 1] == 'L') {
      cout << -1 << '\n';
      continue;
    }

    int64_t ans = 1;

    for (int i = n - 1; i >= 0; i--) {
      if (s[i] == 'S')
        ans = ans * 2 + 1;
      else
        ans++;
    }

    cout << ans << '\n';
  }

  return 0;
}
