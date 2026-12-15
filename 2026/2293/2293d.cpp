/*!
 * author: manhhomienbienthuy
 * created: 2026-12-15T02:51:08+00:00
 * https://codeforces.com/contest/2293/problem/D
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int MAX = 3e5;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<int64_t> fac(MAX + 1, 1);
  for (int i = 1; i <= MAX; i++) {
    fac[i] = fac[i - 1] * i % MOD;
  }

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int& x : a) cin >> x;

    sort(a.begin(), a.end());

    int64_t diff = 1LL * n * (n - 1);

    for (int i = 0, j; i < n; i = j) {
      for (j = i + 1; j < n && a[j] == a[i]; j++);

      int64_t c = j - i;
      diff -= c * (c - 1);
    }

    int64_t ans = fac[n];

    if (n > 1) {
      ans = (ans + fac[n - 1] * (diff % MOD) % MOD) % MOD;
    }

    cout << ans << '\n';
  }

  return 0;
}
