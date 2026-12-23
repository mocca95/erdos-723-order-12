"""A fixed sample for the next open length. No claim of exhaustiveness."""
from collections import Counter
from itertools import product
from supports import partitions, prune

labels = [(1, 1, 2), (1, 2, 1), (1, 2, 2), (0, 2, 2), (2, 0, 2),
          (2, 2, 0), (2, 2, 2), (2, 2, 1), (2, 1, 2), (2, 1, 1)]
columns = [p for p in labels for _ in range(3)]
words = [tuple(sum(a*b for a, b in zip(f, p)) % 3 for p in columns)
         for f in product(range(3), repeat=3) if f != (0, 0, 0)]
assert Counter(30-w.count(0) for w in words) == {18: 18, 27: 8}
with open('sample30.dat') as source:
    for j in range(int(next(source))):
        blocks = []
        for i in range(127):
            k, *b = map(int, next(source).split())
            assert k == len(b) == len(set(b))
            for w in words:
                assert sum(w[p] for p in b) % 3 == 0
                if w.count(0) == 12:
                    assert sum(w[p] != 0 for p in b) <= 3
            blocks.append(b)
        parts = partitions(30, blocks)
        kept, empty = prune(blocks, parts)
        print(j, len(parts), 'partitions, first empty block', empty)
        assert not kept and empty is not None
    assert not source.read().strip()
