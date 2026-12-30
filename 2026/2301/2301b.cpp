/*!
 * author: manhhomienbienthuy
 * created: 2026-12-30T00:42:55+00:00
 * https://codeforces.com/contest/2301/problem/B
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n, m, x, y;
    cin >> n >> m >> x >> y;

    if (x == 1 || y == 1 || x == n || y == m) {
      cout << "Alice\n";
      continue;
    }

    int r = n * m - 5;
    cout << (r & 1 ? "Alice\n" : "Bob\n");
  }

  return 0;
}
