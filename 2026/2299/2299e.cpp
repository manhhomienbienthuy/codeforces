/*!
 * author: manhhomienbienthuy
 * created: 2026-12-21T02:25:57+00:00
 * https://codeforces.com/contest/2299/problem/E
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<string> c(n);
  for (string& x : c) cin >> x;

  cout << c[0] << ' ' << c[1] << '\n';
  cout << c[1] << ' ' << c[2] << '\n';
  cout << c[2] << ' ' << c[0] << '\n';

  return 0;
}
