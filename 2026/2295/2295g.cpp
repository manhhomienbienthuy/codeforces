/*!
 * author: manhhomienbienthuy
 * created: 2026-12-12T14:45:15+00:00
 * https://codeforces.com/contest/2295/problem/G
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int MAX = 5e6;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<int> phi(2 * MAX + 1);
  iota(phi.begin(), phi.end(), 0);

  for (int i = 2; i <= 2 * MAX; i++) {
    if (phi[i] != i) continue;

    for (int j = i; j <= 2 * MAX; j += i) {
      phi[j] -= phi[j] / i;
    }
  }

  int t;
  cin >> t;

  while (t--) {
    int64_t n;
    cin >> n;

    int64_t ans = 0;

    for (int64_t d = 1; d <= n; d++) {
      int64_t q = n / d;
      int64_t cube = q * q % MOD * q % MOD;
      ans = (ans + phi[d] * cube) % MOD;

      q = (n / d + 1) / 2;
      cube = q * q % MOD * q % MOD;
      ans = (ans + phi[2 * d] * cube) % MOD;
    }

    cout << ans << '\n';
  }

  return 0;
}
