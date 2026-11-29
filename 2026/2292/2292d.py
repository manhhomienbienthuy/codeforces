# author: manhhomienbienthuy
# created: 2026-11-27T15:51:18+00:00
# https://codeforces.com/contest/2292/problem/D

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    x = list(map(int, input().split()))
    y = list(map(int, input().split()))

    dp = 0

    for i in range(n - 1, -1, -1):
        diff = x[i] - y[i]
        dp = max(diff + dp, -dp)

    if dp > 0:
        print("Sunny")
    elif dp < 0:
        print("Aubrey")
    else:
        print("Draw")
