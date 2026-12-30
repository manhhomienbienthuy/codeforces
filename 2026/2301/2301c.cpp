/*!
 * author: manhhomienbienthuy
 * created: 2026-12-30T00:46:03+00:00
 * https://codeforces.com/contest/2301/problem/C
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

    vector<int> a(n);
    for (int& x : a) cin >> x;

    int ans = 0;
    vector<vector<int>> dp = {a};

    for (int bit = 19; bit >= 0; bit--) {
      vector<vector<int>> ndp;

      for (auto d : dp) {
        vector<int> zero, one;

        for (int x : d) {
          if ((x >> bit) & 1) {
            one.push_back(x);
          } else {
            zero.push_back(x);
          }
        }

        if ((int)one.size() >= k) ndp.push_back(one);
        if ((int)zero.size() >= k) ndp.push_back(zero);
      }

      if (ndp.empty()) {
        ans += 1 << bit;
      } else {
        dp.swap(ndp);
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
