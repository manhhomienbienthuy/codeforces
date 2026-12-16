/*!
 * author: manhhomienbienthuy
 * created: 2026-12-16T01:50:50+00:00
 * https://codeforces.com/contest/2297/problem/C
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

    int r = n % 4;

    if (!r || n == 1) {
      cout << 1 << '\n';
    } else if (r == 3) {
      cout << 0 << '\n';
    } else {
      cout << 2 << '\n';
    }
  }

  return 0;
}
