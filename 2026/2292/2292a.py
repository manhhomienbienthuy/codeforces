# author: manhhomienbienthuy
# created: 2026-11-27T15:55:23+00:00
# https://codeforces.com/contest/2292/problem/A

import sys
from math import gcd, lcm
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    l, a, b = map(int, input().split())
    x = lcm(gcd(l, a), gcd(l, b))
    print(l // x)
