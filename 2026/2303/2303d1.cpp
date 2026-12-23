/*!
 * author: manhhomienbienthuy
 * created: 2026-12-23T01:49:53+00:00
 * https://codeforces.com/contest/2303/problem/D1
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

    vector<int> v(n);
    for (int i = 0; i < n; i++) {
      int x, h;
      cin >> x >> h;
      v[i] = x + h;
    }

    if (v[n - 1] <= v[0]) {
      cout << 0 << '\n';
      continue;
    }

    int nxt = v[0] + 1;

    for (int i = 1; i < n && nxt < v[n - 1]; i++) {
      if (v[i] == nxt) nxt++;
    }

    cout << (nxt == v[n - 1] ? nxt - v[0] : -1) << '\n';
  }

  return 0;
}
