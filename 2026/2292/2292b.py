# author: manhhomienbienthuy
# created: 2026-11-27T15:56:23+00:00
# https://codeforces.com/contest/2292/problem/B

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n, k, p = map(int, input().split())
    a = sorted(map(int, input().split()))

    pref = [0] * (n + 1)
    for i in range(n):
        pref[i + 1] = pref[i] + a[i]

    ans = 0

    for i in range(k, n + 1, k):
        ans += max(p, pref[i] - pref[i - k])
    ans += pref[n] - pref[n - n % k]

    print(ans)
