"""Generate all rank-four support-33 models and their possible block systems.

Run with Python 3.10+ and assertions enabled. No plane is assumed to exist.
Calling cases() yields model number, design number, and a list of blocks.
"""
from functools import lru_cache
from itertools import product, combinations


def neg(p):
    return tuple(-x % 3 for x in p)


def dot(p, q):
    return (sum(x*y for x, y in zip(p, q)) + 1) % 3 - 1


def projective(r):
    return [v for v in product(range(3), repeat=r) if v < neg(v)]


P = projective(3)
Q = projective(4)
V = Q + list(map(neg, Q))
lines = [frozenset(i for i, p in enumerate(P) if not dot(f, p)) for f in P]
planes = [frozenset(i for i, q in enumerate(Q) if not dot(f, q)) for f in Q]


def profiles30():
    # m_P = 6 - sum_{L through P} e_L, with sum e_L = 12.
    def go(first, left, m):
        if left == 0:
            yield m
            return
        for j in range(first, 13):
            L = lines[j]
            for e in range(2, 1 + min(left, min(m[i] for i in L))):
                yield from go(j+1, left-e, tuple(x-e*(i in L) for i, x in enumerate(m)))

    # Identify profiles related by the elementary operations x_i <- x_i + x_j.
    def move(p, i, j):
        q = tuple((x + (k == i)*p[j]) % 3 for k, x in enumerate(p))
        return P.index(min(q, neg(q)))

    generators = [[move(p, i, j) for p in P] for i in range(3)
                  for j in range(3) if i != j]
    seen = set()
    for m in go(0, 12, (6,)*13):
        if m in seen:
            continue
        queue = [m]
        seen.add(m)
        for t in queue:
            for g in generators:
                u = tuple(t[j] for j in g)
                if u not in seen:
                    seen.add(u)
                    queue.append(u)
        yield m, len(queue)


def lift(m):
    # The triple at infinity is (0,0,0,1). All other directions are (p,t).
    order = sorted((i for i in range(13) if m[i]), key=m.__getitem__)
    basis = min((b for b in combinations(order, 3) if not any(set(b) <= L for L in lines)),
                key=lambda b: sum(100*(m[i] % 3 == 0) + m[i] for i in b))
    choices = []
    for i in order:
        height = [dot(p, P[i]) % 3 for p in product(range(3), repeat=3)]
        options = []
        for t in product(range(4), repeat=3):
            if sum(t) != m[i]:
                continue
            if i in basis and min(t, t[1:] + t[:1], t[2:] + t[:2]) != t:
                continue
            options.append((t, [t[h] for h in height]))
        choices.append(options)

    # Reachable section sizes are a subset of the interval obtained by adding
    # per-fiber minima and maxima, for each of the 27 nonvertical planes.
    n = len(order)
    low = [[0]*27 for _ in range(n+1)]
    high = [[0]*27 for _ in range(n+1)]
    for k in reversed(range(n)):
        for f in range(27):
            a = [u[f] for _, u in choices[k]]
            low[k][f] = low[k+1][f] + min(a)
            high[k][f] = high[k+1][f] + max(a)
    allow = {0, 3, 6, 9, 15}
    ok = [[[any(x+a <= w <= x+b for w in allow) for x in range(31)]
           for a, b in zip(low[k+1], high[k+1])] for k in range(n)]
    ans = [(0, 0, 0)]*13

    def go(k, sums):
        if k == n:
            yield (3,) + sum(ans, ())
            return
        tests = ok[k]
        for t, u in choices[k]:
            for j in range(27):
                if not tests[j][sums[j]+u[j]]:
                    break
            else:
                ans[order[k]] = t
                yield from go(k+1, [x+y for x, y in zip(sums, u)])

    yield from go(0, [0]*27)


def signature(M, H):
    return [(x, tuple(sorted(h for h, L in zip(H, planes) if i in L)))
            for i, x in enumerate(M)]


def equivalent(A, B):
    # 40 colored points. Try all compatible images of a greedily chosen basis.
    if sorted(A) != sorted(B):
        return False
    indices = {v: i % 40 for i, v in enumerate(V)}
    basis = []
    span = {(0,)*4: ()}
    for i in sorted(range(40), key=lambda j: A.count(A[j])):
        if Q[i] in span:
            continue
        basis.append(i)
        span = {tuple((a+j*b) % 3 for a, b in zip(u, Q[i])): t+(j,)
                for u, t in span.items() for j in range(3)}
        if len(basis) == 4:
            break

    def go(images):
        k = len(images)
        if k == 4:
            return True
        tests = [(span[p][:k+1], A[i]) for i, p in enumerate(Q)
                 if span[p][k] and not any(span[p][k+1:])]
        for v in (V if k else Q):
            if B[indices[v]] != A[basis[k]]:
                continue
            rows = list(zip(*(images+[v])))
            for t, color in tests:
                w = tuple(dot(t, r) % 3 for r in rows)
                if w not in indices or B[indices[w]] != color:
                    break
            else:
                if go(images+[v]):
                    return True
        return False

    return go([])


def models():
    seen = []
    totals = []
    for m, size in profiles30():
        number = 0
        for M in lift(m):
            number += 1
            H = tuple(sum(M[i] for i in L) for L in planes)
            assert sum(M) == 33 and set(H) <= {0, 3, 6, 9, 15}
            sig = signature(M, H)
            if not any(equivalent(sig, s) for s in seen):
                seen.append(sig)
                yield M, H
        totals.append((size, number))
    assert totals == [(936, 31), (234, 36), (78, 36), (936, 0), (468, 4), (234, 0)], totals
    assert len(seen) == 8


def signs(M, H):
    # The signed count differences s_i satisfy A s = 0 over the integers.
    # Reduction modulo 101 loses nothing since each row contributes at most 18.
    ids = sorted((i for i, n in enumerate(M) if n), key=lambda i: -M[i])
    A = [[dot(Q[i], f) for i in ids] for f, h in zip(Q, H) if h == 15]
    pivots = []
    for j in range(len(ids)):
        k = len(pivots)
        z = next((r for r in range(k, len(A)) if A[r][j]), None)
        if z is None:
            continue
        A[k], A[z] = A[z], A[k]
        inv = pow(A[k][j], -1, 101)
        A[k] = [a*inv % 101 for a in A[k]]
        for r, row in enumerate(A):
            if r != k:
                A[r] = [(a-row[j]*b) % 101 for a, b in zip(row, A[k])]
        pivots.append(j)
    free = [j for j in range(len(ids)) if j not in pivots]
    opts = [range(-M[i], M[i]+1, 2) for i in ids]
    for t in product(*(opts[j] for j in free)):
        if t > tuple(-a for a in t):
            continue
        s = [0]*40
        for j, a in zip(free, t):
            s[ids[j]] = a
        for j, row in zip(pivots, A):
            x = (50-sum(row[k]*a for k, a in zip(free, t))) % 101 - 50
            if x not in opts[j]:
                break
            s[ids[j]] = x
        else:
            yield tuple((a+b)//2 for a, b in zip(M, s)) + tuple((a-b)//2 for a, b in zip(M, s))


def blocks(M, H):
    # Packed 3-bit counters give the intersections with the weight-18 supports.
    low = [p for p, h in zip(Q, H) if h == 15]
    ids = [i for i, n in enumerate(M) if n]
    mask = {i: sum((dot(Q[i], p) != 0) << (3*k) for k, p in enumerate(low)) for i in ids}
    forbidden = sum(4 << (3*k) for k in range(len(low)))

    def go(start, t, counts):
        if len(t) >= 2:
            for b in product(*[(i, i+40) for i in t]):
                if all(sum(coord) % 3 == 0 for coord in zip(*(V[i] for i in b))):
                    yield tuple(sorted(b))
        for j in range(start, len(ids)):
            i = ids[j]
            if t.count(i) >= M[i] or (counts+mask[i]) & forbidden:
                continue
            yield from go(j, t+(i,), counts+mask[i])

    return sorted(set(go(0, (), 0)))


def fits(m, b):
    return all(b.count(i) <= m[i] for i in b)


def pencil(v, m, B):
    # Remove one occurrence of the center. For each other signed label, list
    # all blocks covering it. The same block type may be used several times.
    star = {i: [] for i, n in enumerate(m) if n}
    for b in B:
        if v in b:
            t = list(b)
            t.remove(v)
            for i in set(t):
                star[i].append((b, t))

    @lru_cache(None)
    def go(rem, slots):
        if not slots:
            return set() if not any(rem) else None
        if sum(rem) < slots:
            return None
        i = min((i for i in star if rem[i]), key=lambda i: len(star[i]))
        good = set()
        for b, t in star[i]:
            if fits(rem, t):
                left = list(rem)
                for x in t:
                    left[x] -= 1
                sub = go(tuple(left), slots-1)
                if sub is not None:
                    good.add(b)
                    good.update(sub)
        return good or None

    left = list(m)
    left[v] -= 1
    return go(tuple(left), 13)


def filtered(m, L):
    B = [b for b in L if fits(m, b)]
    pairs = {p for b in B for p in combinations(b, 2)}
    ids = [i for i, n in enumerate(m) for _ in range(n)]
    if not all(p in pairs for p in combinations(ids, 2)):
        return []
    while True:
        before = len(B)
        for v in sorted(set(ids), key=lambda i: m[i]):
            good = pencil(v, m, B)
            if good is None:
                return []
            B = [b for b in B if v not in b or b in good]
        if len(B) == before:
            return B


def signed_models():
    checks = []
    for M, H in models():
        L = blocks(M, H)
        total = count = 0
        for m in signs(M, H):
            total += 1
            B = filtered(m, L)
            if B:
                count += 1
                yield m, B
        checks.append((total, count))
    assert checks == [(63, 1), (39, 1), (98, 1), (850, 0),
                      (850, 0), (731, 0), (28, 1), (172, 1)], checks


def columns():
    for m, _ in signed_models():
        yield [v for v, n in zip(V, m) for _ in range(n)]


def designs(m, B):
    # The remaining signed labels occur at most twice. For each doubled
    # label choose two singleton labels that force a block containing one
    # copy. Call this copy the first. These choices fix independent swaps.
    assert max(m) == 2 and max(map(len, B)) == 4
    ids = [i for i, n in enumerate(m) for _ in range(n)]
    fixed = {}
    for i, n in enumerate(m):
        if n == 2:
            b = next(b for b in B if b.count(i) == 1 and sum(m[x] == 1 for x in b) >= 2)
            a, c = [x for x in b if m[x] == 1][:2]
            assert [t for t in B if a in t and c in t] == [b]
            fixed[i] = b

    rows = {e: set() for e in combinations(range(len(ids)), 2)}
    for b in B:
        choices = [[j for j, y in enumerate(ids) if x == y] for x in b]
        for t in product(*choices):
            if len(set(t)) < len(t):
                continue
            if any(fixed.get(x) == b and ids.index(x) != j for x, j in zip(b, t)):
                continue
            q = tuple(sorted(t))
            for e in combinations(q, 2):
                rows[e].add(q)

    degrees = [0]*len(ids)

    def go():
        if not rows:
            if min(degrees) == max(degrees) == 13:
                yield []
            return
        pivot = min(rows, key=lambda e: (len(rows[e]), e))
        for b in sorted(rows[pivot]):
            if any(degrees[i] == 13 for i in b):
                continue
            removed = {e: rows.pop(e) for e in combinations(b, 2)}
            bad = set.union(*removed.values())
            for t in bad:
                for e in combinations(t, 2):
                    if e in rows:
                        rows[e].remove(t)
            for i in b:
                degrees[i] += 1
            for sub in go():
                yield [b] + sub
            for i in b:
                degrees[i] -= 1
            for t in bad:
                for e in combinations(t, 2):
                    if e in rows:
                        rows[e].add(t)
            rows.update(removed)

    yield from go()


def cases():
    totals = []
    for i, (m, B) in enumerate(signed_models()):
        n = 0
        for D in designs(m, B):
            assert [sum(len(b) == k for b in D) for k in (2, 3, 4)] == [15, 57, 57]
            yield i, n, sorted(D, key=lambda b: (len(b), b))
            n += 1
        totals.append(n)
    assert totals == [8, 2, 8, 2, 128], totals


if __name__ == "__main__":
    for i, j, D in cases():
        print(i, j, len(D), flush=True)
