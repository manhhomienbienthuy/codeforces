/*!
 * author: manhhomienbienthuy
 * created: 2026-12-05T14:39:31+00:00
 * https://codeforces.com/contest/2294/problem/B
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int64_t x, k;
    cin >> x >> k;

    int64_t mn = k + k / 2, mx = 3 * k - k / 2;

    cout << (mn <= x && x <= mx ? "YES\n" : "NO\n");
  }

  return 0;
}
