/*!
 * author: manhhomienbienthuy
 * created: 2026-12-07T11:40:57+00:00
 * https://codeforces.com/gym/106881/problem/A
 */

#include <bits/stdc++.h>
using namespace std;

const int64_t LIM = 1e9 + 1;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;

  vector<int> d(n + 1);
  for (int i = 0; i < n; i++) cin >> d[i + 1];

  int64_t need = 0;
  bool ok = true;

  for (int i = n; i > 0; i--) {
    int64_t len = d[i] - d[i - 1];

    if (2 * len > m) {
      ok = false;
      break;
    }

    int64_t gain = m - 2 * len, trips = 1;

    if (need > 0) {
      if (gain == 0) {
        ok = false;
        break;
      }

      trips = (need + gain - 1) / gain;
    }

    need += 2LL * trips * len;
    need = min(need, LIM);
  }

  if (!ok) {
    cout << "impossible\n";
  } else if (need < LIM) {
    cout << need << '\n';
  } else {
    cout << "many\n";
  }

  return 0;
}
