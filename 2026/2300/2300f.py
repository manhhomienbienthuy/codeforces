# author: manhhomienbienthuy
# created: 2026-12-26T16:13:03+00:00
# https://codeforces.com/contest/2300/problem/F

import sys
from collections import deque
input = sys.stdin.readline

t = int(input())
for _ in range(t):
    n = int(input())
    a = list(map(int, input().split()))
    b = list(map(int, input().split()))

    if a == b:
        print(0)
        continue

    up = down = True
    for i in range(n - 1):
        if b[i] < b[i + 1]:
            down = False
        else:
            up = False

    if up or down:
        print(1)
        continue

    for i, up in((n, True), (1, False)):
        p = b.index(i)
        ok = True
        for j in range(n - 1):
            if (b[j] < b[j + 1]) != ((j < p) == up):
                ok = False
                break
        if ok:
            break
    else:
        print(-1)
        continue

    pos = [0] * (n + 1)
    for i in range(n):
        pos[a[i]] = i + 1

    def calc(l):
        inset = [False] * (n + 1)
        for x in b[:l]:
            inset[x] = True

        runs = []
        for v in range(1, n + 1):
            flag = inset[v]
            p = pos[v]
            if not runs or runs[-1][0] != flag:
                runs.append([flag, p])
            elif flag == (p > runs[-1][1]):
                runs[-1][1] = p

        last = deque()
        first = deque()
        lo = mx = 0
        for hi in range(len(runs)):
            flag, p = runs[hi]
            if flag:
                while last and runs[last[-1]][1] <= p:
                    last.pop()
                last.append(hi)
            else:
                while first and runs[first[-1]][1] >= p:
                    first.pop()
                first.append(hi)

            while last and first and runs[last[0]][1] > runs[first[0]][1]:
                if last[0] == lo:
                    last.popleft()
                if first[0] == lo:
                    first.popleft()
                lo += 1
            mx = max(mx, hi - lo + 1)

        return 1 + len(runs) - mx

    ans = min(calc(p), calc(p + 1))
    print(ans)
