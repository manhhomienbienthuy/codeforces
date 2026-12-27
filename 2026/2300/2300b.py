# author: manhhomienbienthuy
# created: 2026-12-26T14:49:58+00:00
# https://codeforces.com/contest/2300/problem/B

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n, m, l1, r1, l2, r2 = map(int, input().split())

    d = l2 - l1 - 1
    e = l1 - l2 - 1

    fish = 0
    if n <= l1:
        fish = 0
    elif d >= 0:
        fish = 10**30
    else:
        fish = (n - l1 - 1) // (-d) + 1

    cat = 0
    if m + l1 <= l2:
        cat = 0
    elif e >= 0:
        cat = 10**30
    else:
        cat = (m + e) // (-e) + 1

    print('Fish' if cat < fish else 'Cat')
