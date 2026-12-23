"""One local model for a possible d4 = 32. No claim of extendibility.

Check the moment data and enumerate partitions of one local pair design.
This example plays no part in the proofs.
"""
from collections import Counter
from itertools import product, combinations

if not __debug__:
    raise RuntimeError("Run without -O")

directions = [
    (0,0,0,1), (0,1,1,0), (0,1,1,1), (0,1,2,0),
    (1,0,1,0), (1,0,1,1), (1,0,2,0), (1,1,0,0),
    (1,1,0,1), (1,1,1,0), (1,1,1,1), (1,1,1,2),
    (1,1,2,1), (1,2,0,1), (1,2,1,2), (1,2,2,0),
]


def negative(p):
    return tuple(-x % 3 for x in p)


points = directions + list(map(negative, directions))
assert len(set(points)) == 32
supports = []
for f in product(range(3), repeat=4):
    if f < negative(f):
        supports.append({i for i, p in enumerate(points)
                         if sum(a*b for a, b in zip(p, f)) % 3})
print("weights", sorted(Counter(map(len, supports)).items()))
assert Counter(map(len, supports)) == {18: 16, 24: 24}
blocks = []
for n in [2, 3, 4]:
    for q in combinations(range(32), n):
        if any(sum(points[i][j] for i in q) % 3 for j in range(4)):
            continue
        if any(len(s) == 18 and s.issuperset(q) and n == 4 for s in supports):
            continue
        blocks.append(q)
pairs = Counter(p for q in blocks for p in combinations(q, 2))
assert len(pairs) == 496 and max(pairs.values()) == 1
print("block sizes", sorted(Counter(map(len, blocks)).items()))
star = [[j for j, q in enumerate(blocks) if i in q] for i in range(32)]
assert all(len(pencil) == 13 for pencil in star)
masks = [sum(1 << x for x in q) for q in blocks]
covered = set()
sizes = Counter()


def partitions(left, chosen):
    if not left:
        sizes[len(chosen)] += 1
        covered.update(combinations(sorted(chosen), 2))
    elif len(chosen) < 13:
        first = (left & -left).bit_length() - 1
        for j in star[first]:
            if masks[j] & left == masks[j]:
                partitions(left ^ masks[j], chosen + [j])


partitions((1 << 32) - 1, [])
assert covered == {(i, j) for i, j in combinations(range(len(blocks)), 2)
                   if not masks[i] & masks[j]}
print("partitions of size <= 13", sum(sizes.values()))
print("disjoint pairs individually extendible", len(covered))
