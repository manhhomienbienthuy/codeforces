/*!
 * author: manhhomienbienthuy
 * created: 2026-12-25T00:43:15+00:00
 * https://codeforces.com/contest/2305/problem/E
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

    map<pair<int, int64_t>, int64_t> cnt;

    int s = 1;
    int64_t b = 0, ans = 0;

    cnt[{s, b}] = 1;

    for (int i = 0; i < n; i++) {
      char op;
      cin >> op;

      if (op == 'S') {
        s = -s;
        b = -b;
      } else {
        int64_t x;
        cin >> x;
        b += x;
      }

      ans += cnt[{s, b}];
      cnt[{s, b}]++;
    }

    cout << ans << '\n';
  }

  return 0;
}
