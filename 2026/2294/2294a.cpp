/*!
 * author: manhhomienbienthuy
 * created: 2026-12-05T14:34:56+00:00
 * https://codeforces.com/contest/2294/problem/A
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
    string s;
    cin >> n >> s;

    int i;
    for (i = 1; i < n && s[i] == s[0]; i++);

    cout << i << '\n';
  }

  return 0;
}
