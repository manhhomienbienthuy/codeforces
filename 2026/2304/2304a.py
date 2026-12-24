# author: manhhomienbienthuy
# created: 2026-12-23T23:38:29+00:00
# https://codeforces.com/contest/2304/problem/A

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    a = list(map(int, input().split()))
    print(max(a[0] - 1, a[-1] - 1, max(a) - 2))
