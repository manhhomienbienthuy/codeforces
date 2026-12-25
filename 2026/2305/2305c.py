# author: manhhomienbienthuy
# created: 2026-12-24T23:43:06+00:00
# https://codeforces.com/contest/2305/problem/C

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    a = list(map(int, input().split()))
    a = [a[0]] + a + [a[-1]]

    ans = 0

    for i in range(1, n + 1):
        if abs(a[i] - a[i - 1]) > 1:
            print(-1)
            break

        if a[i - 1] >= a[i] <= a[i + 1]:
            ans += 1
    else:
        print(ans)
