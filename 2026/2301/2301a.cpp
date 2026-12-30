/*!
 * author: manhhomienbienthuy
 * created: 2026-12-30T00:40:12+00:00
 * https://codeforces.com/contest/2301/problem/A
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

    int ans = 0;
    vector<int> a(n);
    vector<bool> exist(201);

    for (int i = 0; i < n; i++) {
      cin >> a[i];
      ans += exist[a[i]];

      for (int j = 0; j <= i; j++) {
        exist[a[i] + a[j]] = true;
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
