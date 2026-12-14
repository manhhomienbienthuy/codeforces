# author: manhhomienbienthuy
# created: 2026-12-14T02:02:43+00:00
# https://codeforces.com/contest/2296/problem/E

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    s = input().strip()
    l, r = 0, len(s) - 1
    ok, rev = True, False
    ans = []

    while l <= r:
        first = s[r] if rev else s[l]
        last = s[l] if rev else s[r]

        if last not in 'AEIOU':
            ans.append(last)
            if rev:
                l += 1
            else:
                r -= 1
        elif first in 'AEIOU':
            ans.append(first)
            if rev:
                r -= 1
                rev = False
            else:
                l += 1
                rev = True
        else:
            print(-1)
            break
    else:
        print(''.join(ans[::-1]))
