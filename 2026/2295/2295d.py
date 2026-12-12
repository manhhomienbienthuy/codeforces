# author: manhhomienbienthuy
# created: 2026-12-12T07:03:13+00:00
# https://codeforces.com/contest/2295/problem/D

# author: manhhomienbienthuy
# created: 2026-12-12T04:45:33+00:00
# https://codeforces.com/contest/2295/problem/A

import sys
input = sys.stdin.readline

dir = {
    'L': 1,
    'R': 1,
    'U': 2,
    'D': 2,
}

t = int(input())
for _ in range(t):
    n = int(input())
    s = input().strip()

    ans, cur = 0, 1

    for i in range(1, n):
        if dir[s[i]] == dir[s[i - 1]]:
            if s[i] != s[i - 1]:
                ans += cur
            cur += 1
        else:
            cur = 1

    print(ans)
