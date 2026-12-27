# author: manhhomienbienthuy
# created: 2026-12-26T15:24:04+00:00
# https://codeforces.com/contest/2300/problem/D

import sys
input = sys.stdin.readline

MOD = 998244353

t = int(input())
for _ in range(t):
    n, m = map(int, input().split())
    a = list(map(int, input().split()))

    ans = 1
    for i in range(n):
        ans = ans * min(i + 1, m - a[i] + 1) % MOD
    print(ans)
