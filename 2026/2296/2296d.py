# author: manhhomienbienthuy
# created: 2026-12-13T13:41:57+00:00
# https://codeforces.com/contest/2296/problem/D

import sys
input = sys.stdin.readline

n = int(input())
ans = set()
using = {}

for i in range(n):
    u, f = input().split()
    f = int(f)

    for j in range(f):
        p = input().strip()
        if p not in using:
            using[p] = u
        elif using[p] != u:
            ans.add(p)

print(len(ans))
print(*ans, sep='\n')
