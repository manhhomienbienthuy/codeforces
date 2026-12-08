/*!
 * author: manhhomienbienthuy
 * created: 2026-12-07T10:45:13+00:00
 * https://codeforces.com/gym/106881/problem/C
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, c;
  cin >> n >> c;

  vector<int> a(n);
  for (int& x : a) cin >> x;

  sort(a.begin(), a.end());

  int64_t ans = 0;
  int cur = 0, l = 0, r = n - 1;

  while (l <= r) {
    if (cur + a[r] <= c) {
      cur = a[r];
      r--;
      ans++;
    } else if (cur + a[l] <= c) {
      cur = a[l];
      l++;
      ans++;
    } else {
      cur = 0;
      ans++;
    }
  }

  cout << ans << '\n';

  return 0;
}
