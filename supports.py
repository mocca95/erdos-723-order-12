"""Check the extensions of the signed column designs for lengths 32 and 33."""
from collections import Counter
from itertools import combinations
from subprocess import run
from sys import argv

if not __debug__:
    raise RuntimeError("Enable Python assertions")


def partitions(n, blocks):
    masks = [sum(1 << x for x in b) for b in blocks]
    star = [[(j, masks[j]) for j, b in enumerate(blocks) if i in b] for i in range(n)]
    assert all(len(s) == 13 for s in star)
    assert all(2 <= len(b) <= 4 for b in blocks)
    assert Counter(p for b in blocks for p in combinations(sorted(b), 2)) == Counter(
        combinations(range(n), 2))

    def extend(free, path):
        if not free:
            yield path
            return
        if free.bit_count() > 4 * (13 - len(path)):
            return
        first = (free & -free).bit_length() - 1
        for j, mask in star[first]:
            if free & mask == mask:
                yield from extend(free ^ mask, path + (j,))

    return list(extend((1 << n) - 1, ()))


def prune(blocks, parts):
    lines = [f"{len(blocks)} {len(parts)}"]
    for row in blocks + parts:
        lines.append(' '.join(map(str, (len(row), *sorted(row)))))
    out = run(['tmp/resolutions'], text=True, input='\n'.join(lines)+'\n',
              capture_output=True, check=True).stdout.split()
    if out[0] == 'empty':
        return [], int(out[1])
    assert out[0] == 'stable' and len(out) > 1
    return [frozenset(parts[int(i)]) for i in out[1:]], None


def forced_arc(n, blocks, kept):
    # A sole candidate for a pair of disjoint blocks must be selected.
    freq = Counter(p for r in kept for p in combinations(sorted(r), 2))
    forced = [r for r in kept if any(freq[p] == 1 for p in combinations(sorted(r), 2))]
    assert len(forced) == 40 - n and len(set(forced)) == len(forced)
    arc = [set(b) | {i for i, r in enumerate(forced, n) if j in r}
           for j, b in enumerate(blocks)]
    # At a point with 12 secants, all non-neighbours lie on the last line.
    for i, r in enumerate(forced, n):
        if len(r) == 12:
            line = {i} | {j for j, s in enumerate(forced, n) if not r & s}
            if line not in arc:
                arc.append(line)
    assert len(arc) == 130 and all(len(b) == 4 for b in arc)
    assert Counter(p for b in arc for p in combinations(sorted(b), 2)) == Counter(
        combinations(range(40), 2))
    return arc


def subplanes(arc):
    # Each candidate is checked directly. Completeness is not needed.
    planes = set()
    for a, b in combinations(arc, 2):
        if not a & b:
            continue
        x = a | b
        while len(x) < 13:
            old = len(x)
            for block in arc:
                if len(block & x) >= 2:
                    x |= block
                    if len(x) > 13:
                        break
            if len(x) == old:
                break
        if len(x) == 13 and all(len(block & x) in (1, 4) for block in arc):
            planes.add(frozenset(x))
    return len(planes), max(sum(b <= x for x in planes) for b in arc)


def verify(case):
    n, i, j, design = case
    blocks = sorted(map(frozenset, design), key=lambda s: (len(s), sum(1 << x for x in s)))
    parts = partitions(n, blocks)
    kept, empty = prune(blocks, parts)
    summary = f"{n} model {i} design {j} blocks {len(blocks)} partitions {len(parts)}"
    if empty is not None:
        return f"{summary} no resolution at {empty}"
    count, maximum = subplanes(forced_arc(n, blocks, kept))
    assert maximum >= 3, (n, i, j, count, maximum)
    return (f"{summary} retained {len(kept)} subplanes {count} "
            f"maximum on one line {maximum}")


if __name__ == '__main__':
    from multiprocessing import Pool
    for length in (argv[1:] or ['32', '33']):
        if length == '32':
            from columns32 import cases
        else:
            assert length == '33'
            from columns33 import cases
        jobs = [(int(length), *job) for job in cases()]
        print('length', length, 'designs', len(jobs), flush=True)
        assert jobs
        with Pool(4) as pool:
            for answer in pool.imap(verify, jobs):
                print(answer, flush=True)
