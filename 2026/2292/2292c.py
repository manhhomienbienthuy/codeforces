# author: manhhomienbienthuy
# created: 2026-11-27T15:46:27+00:00
# https://codeforces.com/contest/2292/problem/C

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    s = input().strip()

    if n & 1:
        print('NO')
        continue

    for i in range(n - 1):
        if s[i] == s[i + 1]:
            print('YES')
            break
    else:
        print('NO')
