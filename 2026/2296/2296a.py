# author: manhhomienbienthuy
# created: 2026-12-14T05:16:35+00:00
# https://codeforces.com/contest/2296/problem/A

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    s = input().strip()
    a = input().strip()
    b = input().strip()

    flip, ca, cb = 0, 0, 0

    for i in range(n):
        ca += (ord(a[i]) - 48) ^ flip
        cb += (ord(b[i]) - 48) ^ flip

        if i < n - 1 and s[i] == 'S':
            flip ^= 1

    print('YES' if ca == cb else 'NO')
