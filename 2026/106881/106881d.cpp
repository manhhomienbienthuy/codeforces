/*!
 * author: manhhomienbienthuy
 * created: 2026-12-10T02:36:10+00:00
 * https://codeforces.com/gym/106881/problem/D
 */

#include <bits/stdc++.h>
using namespace std;

int ask(uint64_t x) {
  cout << "query " << x << '\n';
  int id;
  cin >> id;
  if (id == -1) exit(0);
  return id;
}

void dfs(uint64_t base, int hi, int mn_id, int mx_id, vector<int>& ans) {
  if (mn_id == mx_id) {
    ans.push_back(mn_id);
    return;
  }

  int lo = 0, up = hi + 1;
  map<int, int> res;
  res[0] = mx_id;

  while (lo + 1 < up) {
    int mid = (lo + up) / 2;

    uint64_t low = (uint64_t{1} << mid) - 1;
    uint64_t full = (uint64_t{1} << (hi + 1)) - 1;
    uint64_t x = base | (full ^ low);

    int id = ask(x);
    res[mid] = id;

    if (id != mn_id) {
      lo = mid;
    } else {
      up = mid;
    }
  }

  int k = lo;
  int rmn_id = res[k];

  uint64_t left_mask = (uint64_t{1} << k) - 1;
  int lmx_id;

  if (k == 0) {
    lmx_id = mn_id;
  } else {
    lmx_id = ask(base | left_mask);
  }

  dfs(base, k - 1, mn_id, lmx_id, ans);

  uint64_t rbase = base | (uint64_t{1} << k);
  dfs(rbase, k - 1, rmn_id, mx_id, ans);
}

int main() {
  ios::sync_with_stdio(false);
  // cin.tie(nullptr);

  int n;
  cin >> n;

  uint64_t all = (uint64_t{1} << 32) - 1;

  int mn_id = ask(0);
  int mx_id = ask(all);

  vector<int> ans;
  ans.reserve(n);

  dfs(0, 31, mn_id, mx_id, ans);

  cout << "answer";
  for (int id : ans) cout << ' ' << id;
  cout << '\n';

  return 0;
}
