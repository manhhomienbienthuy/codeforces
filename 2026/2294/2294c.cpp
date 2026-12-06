/*!
 * author: manhhomienbienthuy
 * created: 2026-12-05T14:46:24+00:00
 * https://codeforces.com/contest/2294/problem/C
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

    vector<int> a(n);
    for (int& x : a) cin >> x;

    vector<int64_t> pref(n + 1);
    for (int i = 0; i < n; i++) pref[i + 1] = pref[i] + a[i];

    int64_t s = pref[n], ans = 0;

    unordered_map<int64_t, int> cnt;

    for (int j = 2; j < n; j++) cnt[pref[j]]++;

    for (int i = 1; i < n - 1; i++) {
      int64_t x = pref[i];

      if (x == -1) {
        if (s == -1) {
          ans += n - i - 1;
        }
      } else {
        int64_t num = x * (s + 1), den = x + 1;

        if (num % den == 0) {
          int64_t y = num / den;
          auto it = cnt.find(y);

          if (it != cnt.end()) {
            ans += it->second;
          }
        }
      }

      cnt[pref[i + 1]]--;
    }

    cout << ans << '\n';
  }

  return 0;
}
