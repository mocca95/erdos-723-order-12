"""Finite cross-checks for the hand calculations in weights723.tex.

This program never constructs or postulates an order-12 plane. In particular
it does not verify the separate maximal-arc hypothesis (H).
"""
from collections import Counter
from itertools import product, combinations_with_replacement

if not __debug__:
    raise RuntimeError("Run Python without -O so checks are enabled")


points = [p for p in product(range(3), repeat=3) if p < tuple(-v % 3 for v in p)]


def incident(p, line):
    return sum(a * b for a, b in zip(p, line)) % 3 == 0


lines = [frozenset(i for i, p in enumerate(points) if incident(p, q)) for q in points]
assert len(lines) == 13 and all(len(line) == 4 for line in lines)


def spectra(n):
    def extend(i, excess, mult, exc):
        if not excess:
            yield tuple(mult), tuple(exc)
            return
        for j in range(i, 13):
            max_index = min(excess, min(mult[p] for p in lines[j]))
            for e in range(2, max_index + 1):
                yield from extend(j + 1, excess - e,
                                  [m - e * (p in lines[j]) for p, m in enumerate(mult)],
                                  exc + [(j, e)])
    yield from extend(0, 3 * (n - 26), [n - 24] * 13, [])


def zero_sum(t):
    return any(all(sum(sign * points[p][j] for p, sign in zip(t, signs)) % 3 == 0
                   for j in range(3)) for signs in product([1, -1], repeat=len(t)))


def long_lines(n, mult, exc):
    low = [line for j, line in enumerate(lines) if j not in dict(exc)]
    active = [sum(p not in line for line in low) for p in range(13)]
    usable = [p for p in range(13) if mult[p]]
    maximum = 3 * len(low) // min(active[p] for p in usable)
    for k in range(4, maximum + 1):
        for t in combinations_with_replacement(usable, k):
            if n >= 28 and not any(active[p] == 7 for p in t):
                continue
            if any(t.count(p) > mult[p] for p in set(t)):
                continue
            if any(sum(p not in line for p in t) > 3 for line in low):
                continue
            if zero_sum(t):
                yield t


for n in range(26, 30):
    types = Counter()
    for mult, exc in spectra(n):
        assert sum(mult) == n
        assert n < 28 or any(mult[p] and sum(p not in lines[j] for j in range(13)
                                            if j not in dict(exc)) == 7 for p in range(13))
        assert not list(long_lines(n, mult, exc))
        types[tuple(sorted(e for j, e in exc))] += 1
    print(n, dict(types), 'no long line through the selected directions')

for n in [31, 32]:
    good = []
    for pairs in range((n - 31) * (n // 2) + 1):
        if 18*n*n - 1125*n + 17280 + 18*pairs >= 0:
            good.append(pairs)
    assert good == ([] if n == 31 else [16])
    print(n, 'admissible repeated-pair counts', good)
