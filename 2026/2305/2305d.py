# author: manhhomienbienthuy
# created: 2026-12-24T23:55:32+00:00
# https://codeforces.com/contest/2305/problem/D

import sys
from heapq import heapify, heappop, heappush
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())

    cnt = {}
    for x in map(int, input().split()):
        cnt[x] = cnt.get(x, 0) + 1

    pq = list(cnt.keys())
    heapify(pq)

    ans = 0

    while pq:
        x = heappop(pq)
        k = cnt[x]

        if x == 1 << 30:
            ans += k * (k - 1) // 2
            break

        if k <= 1:
            continue

        ans += k - 1

        nxt = x + (x & -x)
        if nxt not in cnt:
            cnt[nxt] = 0
            heappush(pq, nxt)

        cnt[nxt] += k - 1

    print(ans)
