# author: manhhomienbienthuy
# created: 2026-12-14T02:28:11+00:00
# https://codeforces.com/contest/2296/problem/F

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n, k = map(int, input().split())
    a = sorted(map(int, input().split()), reverse=True)

    s = sum(a)
    ans, pref = -10**18, 0

    for r in range(1, min(k + 1, n + 1)):
        pref += a[r - 1]
        team_b = a[r] if r < n else 0
        diff = pref + (k - r) * a[0] - k * team_b
        ans = max(ans, diff)

    print(ans / s)
