# author: manhhomienbienthuy
# created: 2026-12-12T05:02:12+00:00
# https://codeforces.com/contest/2295/problem/E

import sys
from bisect import bisect_right
input = sys.stdin.readline


t = int(input())
for _ in range(t):
    n = int(input())

    p = []
    for i in range(n):
        x, y = map(int, input().split())
        p.append((x, y))
    p = sorted(p)
    q = [x[1] for x in p]

    dp = []
    for x in q:
        p = bisect_right(dp, x)
        if p >= len(dp):
            dp.append(x)
        else:
            dp[p] = x

    print(len(dp))
