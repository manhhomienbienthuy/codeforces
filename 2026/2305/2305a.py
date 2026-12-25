# author: manhhomienbienthuy
# created: 2026-12-24T14:45:08+00:00
# https://codeforces.com/contest/2305/problem/A

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    a, d, l, r, k = map(int, input().split())
    s = r + 1 if l <= a <= r else a

    for i in range(k-1):
        s += d
        if l <= s <= r:
            s = r + 1

    print(s)
