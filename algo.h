/*!
 * author: manhhomienbienthuy
 * C++ template for Codeforces
 *
 * Conventions:
 * - Most indexes are 0-based unless stated otherwise.
 * - Half-open interval [l, r) includes l but excludes r.
 * - Closed interval [l, r] includes both endpoints.
 */

#ifdef ONLINE_JUDGE
#pragma GCC optimize("Ofast,unroll-loops")
#endif

#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int MAX = 510000;

/*
 * Binary exponentiation / fast modular exponentiation.
 *
 * What it is:
 *   Computes a^p mod m in O(log p), instead of multiplying p times.
 *
 * Use when:
 *   - Calculating a large power under modulo.
 *   - Computing modular inverse a^(MOD-2) when MOD is prime.
 *   - Matrix exponentiation and repeated squaring problems.
 */
int64_t pw(int64_t a, int64_t p, int64_t m = MOD) {
  int64_t r = 1;

  for (a %= m; p > 0; p >>= 1, a = a * a % m) {
    if (p & 1) r = r * a % m;
  }

  return r;
}

/*
 * Factorials and modular inverses.
 *
 * Abbreviations:
 *   fac[i]  = i! mod MOD.
 *   finv[i] = inverse of i! mod MOD.
 *   inv_[i] = modular multiplicative inverse of i.
 *
 * Use when:
 *   - Computing combinations C(n, k), permutations, multinomial coefficients.
 *   - Many combinatorics queries under a prime MOD.
 *
 * Requirements:
 *   - MOD must be prime.
 *   - Every required n must satisfy n < MAX and normally n < MOD.
 *
 * Complexity:
 *   - Initialization: O(MAX).
 *   - Each C(n, k): O(1).
 */
int64_t fac[MAX], finv[MAX], inv_[MAX];

void fact_init() {
  fac[0] = fac[1] = 1;
  finv[0] = finv[1] = 1;
  inv_[1] = 1;

  for (int i = 2; i < MAX; i++) {
    fac[i] = fac[i - 1] * i % MOD;
    inv_[i] = MOD - inv_[MOD % i] * (MOD / i) % MOD;
    finv[i] = finv[i - 1] * inv_[i] % MOD;
  }
}

int64_t combination(int n, int k) {
  if (k < 0 || k > n) return 0;
  return fac[n] * finv[k] % MOD * finv[n - k] % MOD;
}

/*
 * LCS = Longest Common Subsequence.
 *
 * What it is:
 *   Finds the maximum-length sequence that appears in two sequences in the
 *   same relative order. Elements do not need to be contiguous.
 *
 * Use when:
 *   - Comparing two strings or arrays while allowing deletions.
 *   - Finding the minimum insertions/deletions needed to transform sequences.
 *   - Problems asking for a common subsequence, not a common substring.
 *
 * Complexity: O(n*m) time and O(n*m) memory.
 */
int lcs(vector<int>& s1, int n, vector<int>& s2, int m) {
  vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (s1[i] == s2[j]) {
        dp[i + 1][j + 1] = dp[i][j] + 1;
      } else {
        dp[i + 1][j + 1] = max(dp[i][j + 1], dp[i + 1][j]);
      }
    }
  }

  return dp[n][m];
}

/*
 * LIS = Longest Strictly Increasing Subsequence.
 *
 * What it is:
 *   Finds the longest subsequence whose values are strictly increasing.
 *
 * Use when:
 *   - Keeping the largest ordered subset while deleting other elements.
 *   - Chain/nesting problems after sorting one dimension.
 *   - Minimum deletions needed to make an array strictly increasing.
 *
 * Complexity: O(n log n) time and O(n) memory.
 * Note: Replace lower_bound with upper_bound for a non-decreasing subsequence.
 */
int find_lis(const vector<int>& a) {
  vector<int> dp;

  for (int x : a) {
    int pos = (int)(lower_bound(dp.begin(), dp.end(), x) - dp.begin());
    if (pos == (int)dp.size())
      dp.push_back(x);
    else
      dp[pos] = x;
  }

  return (int)dp.size();
}

/*
 * Double rolling hash.
 *
 * What it is:
 *   Represents each substring by two polynomial hashes. Equal hashes strongly
 *   suggest equal substrings, although a collision is still theoretically
 * possible.
 *
 * Use when:
 *   - Comparing many substrings quickly.
 *   - Checking repeated patterns, palindromes with a reversed string, or LCP.
 *   - Binary searching the answer for substring-equality problems.
 *
 * Complexity:
 *   - Build: O(n).
 *   - Hash of [l, r): O(1).
 */
struct rolling_hash {
  static const int MOD1 = 1000000007;
  static const int MOD2 = 1000000009;
  static const int BASE1 = 91138233;
  static const int BASE2 = 97266353;

  int n;
  vector<int> h1, h2, p1, p2;

  rolling_hash(const string& s) {
    n = (int)s.size();

    h1.assign(n + 1, 0);
    h2.assign(n + 1, 0);
    p1.assign(n + 1, 1);
    p2.assign(n + 1, 1);

    for (int i = 0; i < n; i++) {
      int x = s[i];

      h1[i + 1] = (int)((1ll * h1[i] * BASE1 + x) % MOD1);
      h2[i + 1] = (int)((1ll * h2[i] * BASE2 + x) % MOD2);

      p1[i + 1] = (int)((1ll * p1[i] * BASE1) % MOD1);
      p2[i + 1] = (int)((1ll * p2[i] * BASE2) % MOD2);
    }
  }

  pair<int, int> get(int l, int r) const {
    int x1 = (int)((h1[r] - 1ll * h1[l] * p1[r - l] % MOD1 + MOD1) % MOD1),
        x2 = (int)((h2[r] - 1ll * h2[l] * p2[r - l] % MOD2 + MOD2) % MOD2);

    return {x1, x2};
  }
};

/*
 * LCP = Longest Common Prefix of two suffixes.
 * Returns how many first characters match between suffixes starting at a and b,
 * limited to at most max_length characters.
 *
 * Use when comparing suffixes/substrings lexicographically or skipping a common
 * prefix before finding the first different character.
 * Complexity: O(log max_length) hash comparisons.
 */
int lcp(const rolling_hash& rh, int a, int b, int mx) {
  int lo = 0, hi = mx;

  while (lo < hi) {
    int mid = (lo + hi + 1) / 2;

    if (rh.get(a, a + mid) == rh.get(b, b + mid))
      lo = mid;
    else
      hi = mid - 1;
  }

  return lo;
}

/*
 * Fenwick tree = Binary Indexed Tree (BIT).
 *
 * What it is:
 *   Maintains prefix sums while supporting point additions.
 *
 * Use when:
 *   - Values change and many prefix/range-sum queries are needed.
 *   - Counting inversions or frequencies after coordinate compression.
 *   - Finding the k-th element from cumulative non-negative frequencies.
 *
 * Complexity: O(log n) per add, sum, range query, or kth query.
 * Indexing: public methods use 0-based indexes; internal tree is 1-based.
 */
struct fenwick {
  int n;
  vector<int64_t> bit;

  fenwick(int n) : n(n), bit(n + 1, 0) {}

  void add(int i, int64_t v) {
    for (i++; i <= n; i += i & -i) bit[i] += v;
  }

  int64_t sum(int i) {
    int64_t r = 0;
    for (i++; i > 0; i -= i & -i) r += bit[i];
    return r;
  }

  int64_t query(int l, int r) {
    if (l > r) return 0;
    return sum(r) - sum(l - 1);
  }

  // Returns the smallest 0-based index whose prefix sum is at least k.
  // Requires all frequencies to be non-negative and 1 <= k <= total sum.
  int kth(int64_t k) {
    int pos = 0;

    int pw = 1;
    while ((pw << 1) <= n) pw <<= 1;

    for (; pw; pw >>= 1) {
      int nxt = pos + pw;

      if (nxt <= n && bit[nxt] < k) {
        k -= bit[nxt];
        pos = nxt;
      }
    }

    return pos;
  }
};

/*
 * SplitMix64 custom hash for unordered_map/unordered_set.
 *
 * What it is:
 *   A randomized hash for integer keys that makes adversarial collision attacks
 *   much less likely than the default integer hash.
 *
 * Use when:
 *   - Using unordered_map/set on Codeforces with untrusted integer input.
 *   - Avoiding worst-case O(n^2) behavior caused by collision-heavy test data.
 *
 * Example: unordered_map<long long, int, FastHash> mp;
 */
struct fast_hash {
  static uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
  }

  size_t operator()(uint64_t x) const {
    static const uint64_t r =
        chrono::steady_clock::now().time_since_epoch().count();
    return splitmix64(x + r);
  }
};

/*
 * Segment tree for point assignment and range maximum query.
 *
 * What it is:
 *   Stores aggregate information for intervals in a binary tree.
 *
 * Use when:
 *   - Array values change and range max/min/sum queries are required.
 *   - Fenwick tree is insufficient because the operation is not a prefix sum.
 *
 * Complexity: O(log n) per update/query, O(n) memory.
 */
struct seg_tree {
  int n;
  vector<int> st;

  seg_tree(int n) : n(n), st(4 * n, 0) {}

  void update(int v, int l, int r, int pos, int val) {
    if (l == r) {
      st[v] = val;
      return;
    }

    int m = (l + r) >> 1;
    if (pos <= m)
      update(v << 1, l, m, pos, val);
    else
      update(v << 1 | 1, m + 1, r, pos, val);

    st[v] = max(st[v << 1], st[v << 1 | 1]);
  }

  void update(int p, int val) { update(1, 0, n - 1, p, val); }

  int query(int v, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return INT_MIN;
    if (ql <= l && r <= qr) return st[v];

    int m = (l + r) >> 1;
    return max(query(v << 1, l, m, ql, qr),
               query(v << 1 | 1, m + 1, r, ql, qr));
  }

  int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

/*
 * Lazy segment tree for range addition and range maximum query.
 *
 * What it is:
 *   A segment tree with lazy propagation. A pending update for a whole interval
 *   is stored at one node and pushed to children only when necessary.
 *
 * Use when:
 *   - Adding a value to every element in [l, r].
 *   - Querying the maximum in [l, r] after many range updates.
 *   - Sweep-line and dynamic programming problems with interval updates.
 *
 * Complexity: O(log n) per range update/query.
 */
struct lazy_seg {
  int n;
  vector<int64_t> mx, lazy;

  lazy_seg(int n) : n(n), mx(4 * n), lazy(4 * n) {}

  void apply(int v, int64_t val) {
    mx[v] += val;
    lazy[v] += val;
  }

  void push(int v) {
    if (!lazy[v]) return;

    apply(v << 1, lazy[v]);
    apply(v << 1 | 1, lazy[v]);
    lazy[v] = 0;
  }

  void add(int v, int l, int r, int ql, int qr, int64_t val) {
    if (ql > r || qr < l) return;

    if (ql <= l && r <= qr) {
      apply(v, val);
      return;
    }

    push(v);

    int m = (l + r) >> 1;
    add(v << 1, l, m, ql, qr, val);
    add(v << 1 | 1, m + 1, r, ql, qr, val);
    mx[v] = max(mx[v << 1], mx[v << 1 | 1]);
  }

  void add(int l, int r, int val) {
    if (l > r) return;

    add(1, 0, n - 1, l, r, val);
  }

  int64_t query(int v, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return INT64_MIN;
    if (ql <= l && r <= qr) return mx[v];

    push(v);

    int m = (l + r) >> 1;
    return max(query(v << 1, l, m, ql, qr),
               query(v << 1 | 1, m + 1, r, ql, qr));
  }

  int64_t query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

/*
 * DSU = Disjoint Set Union, also called Union-Find.
 *
 * What it is:
 *   Maintains a partition of vertices into connected components.
 *
 * Use when:
 *   - Edges are added and connectivity must be checked.
 *   - Kruskal's minimum spanning tree algorithm.
 *   - Grouping equivalent items or processing offline connectivity queries.
 *
 * Complexity: almost O(1) amortized per operation, formally O(alpha(n)).
 */
struct dsu {
  vector<int> p, sz;

  dsu(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }

  int find(int v) {
    while (p[v] != v) v = p[v] = p[p[v]];
    return v;
  }

  bool unite(int a, int b) {
    a = find(a);
    b = find(b);

    if (a == b) return false;

    if (sz[a] < sz[b]) swap(a, b);

    p[b] = a;
    sz[a] += sz[b];

    return true;
  }
};

/*
 * Dijkstra's shortest-path algorithm.
 *
 * What it is:
 *   Computes shortest distances from one source in a weighted graph.
 *
 * Use when:
 *   - Edge weights are non-negative.
 *   - Finding shortest routes, minimum costs, or earliest arrival times.
 *
 * Do not use when:
 *   - Negative edges exist. Consider Bellman-Ford instead.
 *   - All weights are 0/1. Then 0-1 BFS is usually simpler and faster.
 *
 * Complexity: O((n + m) log n) with a binary heap.
 */
vector<int64_t> dijkstra(int n, vector<vector<pair<int, int>>>& g, int src) {
  vector<int64_t> dist(n, INT64_MAX);
  priority_queue<pair<int64_t, int>, vector<pair<int64_t, int>>, greater<>> pq;

  dist[src] = 0;
  pq.push({0, src});

  while (!pq.empty()) {
    auto [d, v] = pq.top();
    pq.pop();

    if (d != dist[v]) continue;

    for (auto [to, w] : g[v]) {
      if (dist[to] > d + w) pq.push({dist[to] = d + w, to});
    }
  }

  return dist;
}

/*
 * KMP prefix function.
 * KMP = Knuth-Morris-Pratt string-matching algorithm.
 *
 * pi[i] is the length of the longest proper prefix of s[0..i] that is also
 * a suffix of s[0..i]. A proper prefix is shorter than the whole string.
 *
 * Use when:
 *   - Finding all occurrences of a pattern in text in linear time.
 *   - Finding string borders, periods, and repeated-prefix structure.
 *
 * Complexity: O(n).
 */
vector<int> prefix_func(const string& s) {
  int n = (int)s.size();
  vector<int> pi(n);

  for (int i = 1, j = 0; i < n; i++) {
    while (j > 0 && s[i] != s[j]) {
      j = pi[j - 1];
    }
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }

  return pi;
}

/*
 * Z-function.
 *
 * z[i] is the length of the longest prefix of s that matches the substring
 * starting at i.
 *
 * Use when:
 *   - Pattern matching by building pattern + separator + text.
 *   - Finding borders, periods, and repeated prefixes.
 *   - Comparing every suffix with the original string.
 *
 * Complexity: O(n).
 */
vector<int> z_func(const string& s) {
  int n = (int)s.size();

  vector<int> z(n);

  for (int i = 1, l = 0, r = 0; i < n; i++) {
    if (i < r) z[i] = min(r - i, z[i - l]);

    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;

    if (i + z[i] > r) {
      l = i;
      r = i + z[i];
    }
  }

  return z;
}

/*
 * Sparse table for RMQ.
 * RMQ = Range Minimum Query.
 *
 * What it is:
 *   Precomputes minima for intervals whose lengths are powers of two.
 *
 * Use when:
 *   - The array never changes.
 *   - There are many minimum queries on closed intervals [l, r].
 *
 * Complexity:
 *   - Build: O(n log n).
 *   - Query: O(1).
 * Do not use this version if point/range updates are needed; use a segment
 * tree.
 */
struct sparse_table {
  int n, lg;
  vector<int> lg2;
  vector<vector<int>> st;

  sparse_table(const vector<int>& a) {
    n = (int)a.size();

    lg2.resize(n + 1);
    lg2[1] = 0;

    for (int i = 2; i <= n; i++) lg2[i] = lg2[i / 2] + 1;

    lg = lg2[n] + 1;

    st.assign(lg, vector<int>(n));
    st[0] = a;

    for (int k = 1; k < lg; k++) {
      for (int i = 0; i + (1 << k) <= n; i++) {
        st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
      }
    }
  }

  int query(int l, int r) {
    int k = lg2[r - l + 1];
    return min(st[k][l], st[k][r - (1 << k) + 1]);
  }
};

/*
 * LCA = Lowest Common Ancestor using binary lifting.
 *
 * What it is:
 *   For two vertices in a rooted tree, LCA is their deepest common ancestor.
 *   up[k][v] stores the 2^k-th ancestor of v.
 *
 * Use when:
 *   - Answering many path-distance or ancestor queries on a static tree.
 *   - Jumping k levels upward.
 *   - Decomposing a path through its lowest common ancestor.
 *
 * Complexity:
 *   - Build: O(n log n).
 *   - LCA, distance, or jump query: O(log n).
 */
struct lca_tree {
  int n, lg;
  vector<int> dep;
  vector<vector<int>> up, g;

  lca_tree(int n) : n(n) {
    lg = 1;

    while ((1 << lg) <= n) lg++;

    dep.assign(n, 0);
    up.assign(lg, vector<int>(n));
    g.assign(n, vector<int>());
  }

  void add_edge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
  }

  void build(int root = 0) {
    vector<int> stk = {root};
    up[0][root] = root;

    vector<bool> vis(n, false);
    vis[root] = true;

    while (!stk.empty()) {
      int v = stk.back();
      stk.pop_back();

      for (int k = 1; k < lg; k++) up[k][v] = up[k - 1][up[k - 1][v]];

      for (int to : g[v]) {
        if (!vis[to]) {
          vis[to] = true;
          dep[to] = dep[v] + 1;
          up[0][to] = v;
          stk.push_back(to);
        }
      }
    }
  }

  int kth(int v, int k) {
    for (int i = 0; i < lg; i++) {
      if (k >> i & 1) v = up[i][v];
    }
    return v;
  }

  int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);

    a = kth(a, dep[a] - dep[b]);

    if (a == b) return a;

    for (int i = lg - 1; i >= 0; i--) {
      if (up[i][a] != up[i][b]) {
        a = up[i][a];
        b = up[i][b];
      }
    }

    return up[0][a];
  }

  int dist(int a, int b) {
    int c = lca(a, b);
    return dep[a] + dep[b] - 2 * dep[c];
  }
};
/*
 * Topological sort using Kahn's algorithm.
 *
 * What it is:
 *   Orders vertices of a directed acyclic graph (DAG) so every edge u -> v
 *   places u before v.
 *
 * Use when:
 *   - Resolving prerequisites or dependencies.
 *   - Scheduling tasks in dependency order.
 *   - Dynamic programming on a DAG.
 *
 * Cycle detection:
 *   If the returned order has fewer than n vertices, the graph has a cycle.
 * Complexity: O(n + m).
 */
vector<int> topo_sort(int n, vector<vector<int>>& g) {
  vector<int> indeg(n);

  for (int v = 0; v < n; v++) {
    for (int to : g[v]) indeg[to]++;
  }

  queue<int> q;
  for (int i = 0; i < n; i++) {
    if (!indeg[i]) q.push(i);
  }

  vector<int> ord;

  while (!q.empty()) {
    int v = q.front();
    q.pop();
    ord.push_back(v);

    for (int to : g[v]) {
      if (!--indeg[to]) q.push(to);
    }
  }

  return ord;
}

/*
 * 2-SAT = 2-Satisfiability, solved with SCC decomposition.
 * SCC = Strongly Connected Component.
 *
 * What it is:
 *   Determines whether boolean variables can satisfy clauses of the form
 *   (variable_u == value_u) OR (variable_v == value_v).
 *
 * Use when:
 *   - Every constraint can be expressed as an OR of exactly two literals.
 *   - Choosing one of two options under pairwise compatibility constraints.
 *   - Scheduling/orientation problems with binary decisions.
 *
 * Encoding:
 *   literal(variable, false) = 2 * variable
 *   literal(variable, true)  = 2 * variable + 1
 *   Negation is literal ^ 1.
 *
 * Complexity: O(number of variables + number of clauses).
 */
struct TwoSat {
  int n;
  vector<vector<int>> g, rg;
  vector<int> ord, comp;
  vector<bool> vis;

  TwoSat(int n)
      : n(n), g(2 * n), rg(2 * n), comp(2 * n, -1), vis(2 * n, false) {}

  void add_clause(int u, bool f, int v, bool gv) {
    int nu = 2 * u + (int)f, lv = 2 * v + (int)!gv;
    int nv = 2 * v + (int)gv, lu = 2 * u + (int)!f;

    g[nu].push_back(lv);
    g[nv].push_back(lu);
    rg[lv].push_back(nu);
    rg[lu].push_back(nv);
  }

  void dfs1(int s) {
    stack<pair<int, int>> st;
    st.push({s, 0});

    vis[s] = true;

    while (!st.empty()) {
      auto& [v, idx] = st.top();

      if (idx < (int)g[v].size()) {
        int u = g[v][idx++];
        if (!vis[u]) {
          vis[u] = true;
          st.push({u, 0});
        }
      } else {
        ord.push_back(v);
        st.pop();
      }
    }
  }

  void dfs2(int s, int c) {
    stack<int> st;
    st.push(s);

    comp[s] = c;

    while (!st.empty()) {
      int v = st.top();
      st.pop();

      for (int u : rg[v])
        if (comp[u] < 0) {
          comp[u] = c;
          st.push(u);
        }
    }
  }

  bool solve(vector<bool>& val) {
    for (int i = 0; i < 2 * n; i++)
      if (!vis[i]) dfs1(i);

    int c = 0;

    for (int i = 2 * n - 1; i >= 0; i--) {
      if (comp[ord[i]] < 0) dfs2(ord[i], c++);
    }

    val.resize(n);

    for (int i = 0; i < n; i++) {
      if (comp[2 * i] == comp[2 * i + 1]) return false;
      val[i] = comp[2 * i] > comp[2 * i + 1];
    }

    return true;
  }
};

/*
 * Digit counting from 1 to n.
 *
 * What it is:
 *   Counts how many times each decimal digit 0..9 occurs when writing every
 *   integer from 1 through n.
 *
 * Use when:
 *   - A direct loop through all numbers is too slow.
 *   - Counting digit frequency by decimal position.
 *   - As a building block for digit-DP-related counting.
 *
 * Complexity: O(10 * log10(n)).
 */
vector<int64_t> count_digits(int n) {
  vector<int64_t> cnt(10);

  int pos = 1;

  while (pos <= n) {
    int high = n / (pos * 10), cur = (n / pos) % 10, low = n % pos;

    for (int d = 1; d <= 9; d++) {
      if (d < cur)
        cnt[d] += (high + 1) * pos;
      else if (d == cur)
        cnt[d] += high * pos + low + 1;
      else
        cnt[d] += high * pos;
    }

    if (high) {
      if (!cur)
        cnt[0] += (high - 1) * pos + low + 1;
      else
        cnt[0] += high * pos;
    }

    pos *= 10;
  }

  return cnt;
}

/*
 * Monotonic queue for sliding-window minimum.
 *
 * What it is:
 *   A deque whose values are kept in increasing order. The front is always the
 *   minimum of the current window.
 *
 * Use when:
 *   - Finding min/max for every fixed-size sliding window.
 *   - Optimizing DP transitions over a moving interval.
 *
 * Complexity: O(n), because every index enters and leaves the deque once.
 * For window maximum, reverse the comparison >= to <=.
 */
void monotonic_queue(const vector<int>& a, int n, int k) {
  deque<int> dq;

  for (int i = 0; i < n; i++) {
    while (!dq.empty() && a[dq.back()] >= a[i]) {
      dq.pop_back();
    }

    dq.push_back(i);

    while (!dq.empty() && dq.front() <= i - k) {
      dq.pop_front();
    }

    if (i >= k - 1) {
      int mn = a[dq.front()];
    }
  }
}

/*
 * SPF = Smallest Prime Factor sieve.
 *
 * What it is:
 *   spf[x] stores the smallest prime that divides x.
 *
 * Use when:
 *   - Factoring many integers smaller than MAX.
 *   - Quickly finding prime divisors, divisor counts, or Euler phi values.
 *
 * Complexity:
 *   - Sieve: O(MAX log log MAX) in this implementation.
 *   - Factorization of x: O(number of prime factors with multiplicity).
 */
int spf[MAX];

void spf_init() {
  for (int i = 2; i < MAX; i++) {
    if (!spf[i]) {
      spf[i] = i;
      for (int64_t j = 1ll * i * i; j < MAX; j += i) {
        if (!spf[j]) spf[j] = i;
      }
    }
  }
}

vector<pair<int, int>> factorize(int x) {
  vector<pair<int, int>> factors;

  while (x > 1) {
    int prime = spf[x];
    int exponent = 0;
    while (x % prime == 0) {
      x /= prime;
      exponent++;
    }
    factors.push_back({prime, exponent});
  }

  return factors;
}

void others() {
  /*
   * Coordinate compression.
   *
   * What it is:
   *   Replaces arbitrary values with their ranks 0..m-1 while preserving order.
   *
   * Use when:
   *   - Values are large/sparse but only their relative order matters.
   *   - Fenwick trees, segment trees, counting frequencies, or sweep-line
   * events require compact indexes.
   *
   * Complexity:
   *   - Build: O(n log n).
   *   - Getting one compressed index with lower_bound: O(log n).
   */
  vector<int> vals;
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());

  int m = (int)vals.size();

  auto gid = [&](int x) {
    return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
  };
}
