# author: manhhomienbienthuy
# created: 2026-12-26T14:47:32+00:00
# https://codeforces.com/contest/2300/problem/A

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    s = input().strip()
    ans = s.count('B') + s.count('RR')
    print(ans)
