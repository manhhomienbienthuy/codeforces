# author: manhhomienbienthuy
# created: 2026-12-12T04:47:09+00:00
# https://codeforces.com/contest/2295/problem/B

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    a = list(map(int, input().split()))
    p = [0] * (n + 1)
    for i in range(n):
        p[a[i] - 1] = i

    ans = 0
    for i in range(n - 1, -1, -1):
        ans += abs(p[i + 1] - p[i])
    print(ans)
