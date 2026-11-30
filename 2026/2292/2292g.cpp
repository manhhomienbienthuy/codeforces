/*!
 * author: manhhomienbienthuy
 * created: 2026-11-30T00:30:00+00:00
 * https://codeforces.com/contest/2292/problem/G
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int m;
    int64_t k;
    cin >> m >> k;

    vector<int64_t> a(m);
    for (int64_t& x : a) cin >> x;

    sort(a.begin(), a.end());

    vector<int64_t> pref(m + 1);
    for (int i = 0; i < m; i++) {
      pref[i + 1] = pref[i] + a[i];
    }

    int64_t ans = 0;

    for (int n = 2, h = 1; n <= m; n <<= 1, h++) {
      int neg = n / 2;
      int64_t cur = -pref[neg];

      if (n == 2) {
        cur += a[m - 1];
      } else {
        int pos = m - n / 4;

        for (int c = 1; c <= h - 2; c++) {
          int cnt = n >> (c + 2);

          for (int j = 0; j < cnt; j++) {
            cur += (int64_t)c * a[pos];
            pos++;
          }
        }

        cur += (int64_t)h * a[m - 1];
      }

      cur -= k * (n - 1);
      ans = max(ans, cur);
    }

    cout << ans << '\n';
  }

  return 0;
}
