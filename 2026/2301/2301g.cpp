/*!
 * author: manhhomienbienthuy
 * created: 2026-12-30T03:46:56+00:00
 * https://codeforces.com/contest/2301/problem/G
 */

#include <bits/stdc++.h>
using namespace std;

const int MAX = 2e5;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<int> mu(MAX + 1, 1);
  vector<bool> prime(MAX + 1, true);
  prime[0] = prime[1] = false;

  for (int p = 2; p <= MAX; p++) {
    if (!prime[p]) continue;

    for (int j = p; j <= MAX; j += p) {
      prime[j] = (j == p);
      mu[j] = -mu[j];
    }

    if (1LL * p * p <= MAX) {
      for (int64_t j = 1LL * p * p; j <= MAX; j += 1LL * p * p) {
        mu[j] = 0;
      }
    }
  }

  vector<vector<int>> divs(MAX + 1);

  for (int d = 1; d <= MAX; d++) {
    if (!mu[d]) continue;

    for (int x = d; x <= MAX; x += d) {
      divs[x].push_back(d);
    }
  }

  int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;

    vector<int> deg(n + 1), cnt1(n + 1);

    for (int i = 0; i < n; i++) {
      int x = a[i], cop = 0;

      for (int d : divs[x]) {
        cop += mu[d] * cnt1[d];
      }

      deg[x] += i - cop;

      for (int d : divs[x]) {
        cnt1[d]++;
      }
    }

    vector<int> cnt2(n + 1);
    for (int i = 0; i < n; i++) {
      int x = b[i], cop = 0;

      for (int d : divs[x]) {
        cop += mu[d] * cnt2[d];
      }

      deg[x] += cop;

      for (int d : divs[x]) {
        cnt2[d]++;
      }
    }

    vector<bool> seen(n);
    bool ok = true;

    for (int x = 1; x <= n; x++) {
      if (deg[x] < 0 || deg[x] >= n || seen[deg[x]]) {
        ok = false;
        break;
      } else {
        seen[deg[x]] = true;
      }
    }

    cout << (ok ? "YES\n" : "NO\n");
  }

  return 0;
}
