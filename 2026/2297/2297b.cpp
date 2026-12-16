/*!
 * author: manhhomienbienthuy
 * created: 2026-12-16T01:47:30+00:00
 * https://codeforces.com/contest/2297/problem/B
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int a, b;
    cin >> a >> b;

    if (a == b) {
      cout << -1 << '\n';
      continue;
    }

    set<int> divs;

    for (int i = 1; i * i <= a; i++) {
      if (!(a % i)) {
        divs.insert(i);
        if (i * i != a) divs.insert(a / i);
      }
    }

    for (int i = 1; i * i <= b; i++) {
      if (!(b % i)) {
        divs.insert(i);
        if (i * i != b) divs.insert(b / i);
      }
    }

    for (int d : divs) {
      if (gcd(a, d) != gcd(b, d)) {
        cout << d << '\n';
        break;
      }
    }
  }

  return 0;
}
