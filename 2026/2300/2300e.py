# author: manhhomienbienthuy
# created: 2026-12-26T15:47:38+00:00
# https://codeforces.com/contest/2300/problem/E

from collections import deque

def ask(i, j):
    print('?', i, j)
    return int(input())

t = int(input())
for _ in range(t):
    n = int(input())
    bad = [False] * (n + 1)
    q = deque(range(1, n + 1))
    c = 1

    while q:
        w = q[0]
        if w == c:
            if len(q) == 1:
                break
            q.rotate(-1)
            continue

        if ask(c, w):
            q.popleft()
        else:
            bad[c] = bad[w] = True
            while bad[c]:
                c += 1

    print('!', c)
