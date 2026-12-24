# author: manhhomienbienthuy
# created: 2026-12-23T23:40:15+00:00
# https://codeforces.com/contest/2304/problem/C

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n, s = map(int, input().split())
    base = n * (n + 1) // 2

    if base > s:
        print(-1)
        continue

    q, r = divmod(s - base, n)
    ans = [1 + q + i for i in range(n)]
    for i in range(r, 0, -1):
        ans[n - i] += 1
    print(*ans)
