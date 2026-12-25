# author: manhhomienbienthuy
# created: 2026-12-24T15:07:07+00:00
# https://codeforces.com/contest/2305/problem/B

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n, m = map(int, input().split())
    g = []
    for i in range(n):
        g.append(input().strip())
    g = sorted(g)

    ok = True

    for i in range(1, n):
        for j in range(m):
            if g[i][j] == '#' and g[i - 1][j] == '.':
                ok = False
                break

        if not ok:
            break

    print('YES' if ok else 'NO')
