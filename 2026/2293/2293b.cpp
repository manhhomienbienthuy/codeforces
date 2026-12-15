/*!
 * author: manhhomienbienthuy
 * created: 2026-12-14T23:38:29+00:00
 * https://codeforces.com/contest/2293/problem/B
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

    if (k > n + 1) {
      cout << "NO\n";
    } else {
      cout << "YES\n" << n + 1 << '\n' << 1;
      for (int i = 0; i < n; i++) cout << ' ' << (3LL << i);
      cout << '\n';
    }
  }

  return 0;
}
