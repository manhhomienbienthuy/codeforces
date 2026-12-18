/*!
 * author: manhhomienbienthuy
 * created: 2026-11-21T16:18:49+00:00
 * https://codeforces.com/contest/2287/problem/D
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int pw(int64_t a, int64_t p, int64_t m = MOD) {
  int64_t r = 1;

  for (a %= m; p > 0; p >>= 1, a = a * a % m) {
    if (p & 1) r = r * a % m;
  }

  return (int)r;
}

void ntt(vector<int>& a, bool inv) {
  int n = (int)a.size();

  for (int i = 1, j = 0; i < n; i++) {
    int bit;

    for (bit = n >> 1; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;

    if (i < j) swap(a[i], a[j]);
  }

  for (int len = 2; len <= n; len <<= 1) {
    int wlen = pw(3, (MOD - 1) / len);
    if (inv) wlen = pw(wlen, MOD - 2);

    for (int i = 0; i < n; i += len) {
      int w = 1;

      for (int j = 0; j < len / 2; j++) {
        int u = a[i + j], v = int(1LL * (a[i + j + len / 2]) * w % MOD);

        int x = (u + v) % MOD, y = (u - v + MOD) % MOD;

        a[i + j] = x;
        a[i + j + len / 2] = y;

        w = int(1LL * w * wlen % MOD);
      }
    }
  }

  if (inv) {
    int ni = pw(n, MOD - 2);

    for (int& x : a) {
      x = int(int64_t(x) * ni % MOD);
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  while (t--) {
    int n;
    string s;
    cin >> n >> s;

    vector<int> p(n);

    for (int& x : p) {
      cin >> x;
      x--;
    }

    vector<int> pi(n);

    for (int i = 1, j = 0; i < n; i++) {
      while (j && s[i] != s[j]) {
        j = pi[j - 1];
      }

      if (s[i] == s[j]) j++;
      pi[i] = j;
    }

    int per = n - pi[n - 1];

    if (per < n && n % per == 0) {
      cout << n << '\n';
      continue;
    }

    int sz = 1;
    while (sz < 2 * n - 1) sz <<= 1;

    vector<int> fs(sz);

    for (int i = 0; i < n; i++) {
      fs[i] = s[i] - 'a' + 1;
    }

    ntt(fs, false);

    vector<int> wt(n);
    uint64_t seed = 0x9e3779b97f4a7c15ULL;

    for (int i = 0; i < n; i++) {
      seed += 0x9e3779b97f4a7c15ULL;

      uint64_t z = seed;
      z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
      z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
      z ^= z >> 31;

      wt[i] = int(z % (MOD - 1)) + 1;
    }

    auto check = [&](int k) {
      vector<int> a(sz);

      for (int j = 0; j < k; j++) {
        a[n - 1 - p[j]] = wt[j];
      }

      ntt(a, false);

      for (int i = 0; i < sz; i++) {
        a[i] = int(int64_t(a[i]) * fs[i] % MOD);
      }

      ntt(a, true);

      unordered_map<int, vector<int>> seen;
      seen.reserve(n * 2);

      for (int i = 0; i < n; i++) {
        int h = a[n - 1 + i];

        if (i) {
          h += a[i - 1];
          if (h >= MOD) h -= MOD;
        }

        auto& ids = seen[h];

        for (int j : ids) {
          bool same = true;

          for (int z = 0; z < k; z++) {
            if (s[(p[z] + i) % n] != s[(p[z] + j) % n]) {
              same = false;
              break;
            }
          }

          if (same) return true;
        }

        ids.push_back(i);
      }

      return false;
    };

    int lo = 0, hi = n;

    while (lo <= hi) {
      int mid = (lo + hi) / 2;

      if (check(mid)) {
        lo = mid + 1;
      } else {
        hi = mid - 1;
      }
    }

    cout << hi << '\n';
  }

  return 0;
}
