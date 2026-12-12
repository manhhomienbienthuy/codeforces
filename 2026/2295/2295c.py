# author: manhhomienbienthuy
# created: 2026-12-12T04:49:39+00:00
# https://codeforces.com/contest/2295/problem/C

import sys
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n, x = map(int, input().split())
    a = [0] + list(map(int, input().split()))
    ans = []

    ok = True

    for i in range(1, n + 1):
        if a[i] >= a[i - 1]:
            ans.append('-')
        elif a[i] == 1:
            if x >= a[i - 1]:
                ans.append('*')
                a[i] = x
            elif x + 1 >= a[i - 1]:
                ans.append('+')
                a[i] = x + 1
            else:
                ok = False
                break
        else:
            if a[i] + x >= a[i - 1]:
                ans.append('+')
                a[i] += x
            elif a[i] * x >= a[i - 1]:
                ans.append('*')
                a[i] *= x
            else:
                ok = False
                break

    print(''.join(ans) if ok else -1)
