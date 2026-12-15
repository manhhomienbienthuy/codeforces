/*!
 * author: manhhomienbienthuy
 * created: 2026-12-14T23:35:35+00:00
 * https://codeforces.com/contest/2293/problem/A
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
    string s;
    cin >> n >> s;

    int ans = 0;

    for (int i = 0, j; i < n; i = j) {
      for (j = i + 1; i < n && s[j] == s[i]; j++);
      ans += (j - i > 1);
    }

    cout << ans << '\n';
  }

  return 0;
}
