# author: manhhomienbienthuy
# created: 2026-12-12T04:45:33+00:00
# https://codeforces.com/contest/2295/problem/A

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    a = map(int, input().split())
    ans = min([x for x in a if x % 3 != 2] or [-1])
    print(ans)
