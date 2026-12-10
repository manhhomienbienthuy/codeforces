/*!
 * author: manhhomienbienthuy
 * created: 2026-12-10T02:19:14+00:00
 * https://codeforces.com/gym/106881/problem/K
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<int> p(n), a(n);
  for (int& x : p) cin >> x;

  set<int> pref;

  for (int i = 0; i < n; i++) {
    auto it = pref.upper_bound(p[i]);
    a[i] = it == pref.end() ? n : *it - 1;
    pref.insert(p[i]);
  }

  for (int x : a) cout << x << ' ';
  cout << '\n';

  return 0;
}
