# author: manhhomienbienthuy
# created: 2026-11-27T16:01:02+00:00
# https://codeforces.com/contest/2292/problem/E

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    a, x, k = map(int, input().split())

    def calc(r, k):
        c = min(k, r)
        rem = r - c
        if rem == 0:
            return r

        cnt = c + 1
        rem -= 1

        q, z = divmod(rem, cnt)
        sm = (cnt + z) * (1 << (q + 1))
        return sm - c - 1

    lo = 0
    hi = 30 * (k + 1)

    while lo <= hi:
        mid = (lo + hi) // 2
        if calc(mid, k) < a + mid * x:
            lo = mid + 1
        else:
            hi = mid - 1

    ans = a + hi * x
    print(ans)
