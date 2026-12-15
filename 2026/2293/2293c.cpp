/*!
 * author: manhhomienbienthuy
 * created: 2026-12-14T23:41:55+00:00
 * https://codeforces.com/contest/2293/problem/C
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

    int ans = 0;
    map<int, int> freq;

    for (int l = -1, r = 0; r < n; r++) {
      freq[a[r]]++;

      if (freq[a[r]] == 2) {
        ans += 1 + (l > -1 && a[r] == a[l]);

        for (l = l + 1; a[l] != a[r]; l++) freq[a[l]]--;
        freq[a[r]]--;
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
