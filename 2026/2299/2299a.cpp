/*!
 * author: manhhomienbienthuy
 * created: 2026-12-20T11:06:44+00:00
 * https://codeforces.com/contest/2299/problem/A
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

    int sz = 1 << n;

    vector<int> mn(sz), mx(sz);

    for (int i = 0; i < sz; i++) {
      cin >> mn[i];
      mx[i] = mn[i];
    }

    bool ok = true;

    for (int len = 2; len <= sz; len <<= 1) {
      int half = len / 2;

      for (int i = 0; i < sz; i += len) {
        int j = i + half;

        if (mx[i] + 1 != mn[j] && mx[j] + 1 != mn[i]) {
          ok = false;
          break;
        }

        mn[i] = min(mn[i], mn[j]);
        mx[i] = max(mx[i], mx[j]);
      }

      if (!ok) break;
    }

    cout << (ok ? "yes\n" : "no\n");
  }

  return 0;
}
