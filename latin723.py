"""Generate and partition transversals, then call the C exact-cover checker.

Run 'cc -std=c11 -O3 latin723.c -o latin723' and 'python3 latin723.py'.
Only the standard library is needed. The C compiler must support unsigned
128-bit integers (GCC or Clang on a 64-bit target).
"""
import itertools
from pathlib import Path
import subprocess
import sys

if not __debug__:
    raise RuntimeError("Run Python without -O so checks are enabled")


ELEMENTS = range(12)


def mul(group, x, y):
    if group == "D12":
        # r^i s^j maps to i + 6*j.  Order of r is 6, s inverts r.
        return (x % 6 + (-1) ** (x // 6) * (y % 6)) % 6 + 6 * (x // 6 ^ y // 6)
    # V_4 by C_3, where V_4 is represented by XOR on 0,1,2,3.
    action = ((0, 1, 2, 3), (0, 2, 3, 1), (0, 3, 1, 2))
    t = x // 4 if group == "A4" else 0
    return (x % 4 ^ action[t][y % 4]) + 4 * ((x // 4 + y // 4) % 3)


def transversals(M, perm=(0,), used_cols=1, used_syms=1):
    """Extensions in lexicographic order, with (0,0) fixed."""
    if len(perm) == 12:
        yield perm
        return
    row = M[len(perm)]
    for col in ELEMENTS:
        c, s = 1 << col, 1 << row[col]
        if not (c & used_cols or s & used_syms):
            yield from transversals(M, perm + (col,), used_cols | c, used_syms | s)


def automorphisms(M):
    """Every map is tested on all products. 0 and two generators suffice."""
    def closure(a, b):
        words = [0]
        for x in words:
            for g in (a, b):
                if M[x][g] not in words:
                    words.append(M[x][g])
        return words

    a, b = next((i, j) for i in ELEMENTS for j in ELEMENTS if len(closure(i, j)) == 12)
    domain = closure(a, b)
    for i, j in itertools.product(ELEMENTS, repeat=2):
        image = closure(i, j)
        if len(image) == 12:
            f = dict(zip(domain, image))
            if all(f[M[x][y]] == M[f[x]][f[y]] for x in ELEMENTS for y in ELEMENTS):
                yield tuple(f[x] for x in ELEMENTS)


def images(M, inv, autos, t):
    for k, b in enumerate(t):
        # Move the point (k,b) to (0,0) before permuting the directions.
        triples = []
        for i, j in enumerate(t):
            x, y = M[inv[k]][i], M[j][inv[b]]
            triples.append((x, y, inv[M[x][y]]))
        for u, v, w in itertools.permutations(range(3)):
            # Odd permutations require simultaneous inversion of xyz = 1.
            h = ELEMENTS if (u + 1) % 3 == v else inv
            for f in autos:
                out = [None] * 12
                for p in triples:
                    out[f[h[p[u]]]] = f[h[p[v]]]
                yield tuple(out)


def prepare(group):
    M = [[mul(group, i, j) for j in ELEMENTS] for i in ELEMENTS]
    assert all(M[0][i] == M[i][0] == i for i in ELEMENTS)
    assert all(M[M[i][j]][k] == M[i][M[j][k]]
               for i, j, k in itertools.product(ELEMENTS, repeat=3))
    inv = [row.index(0) for row in M]
    autos = list(automorphisms(M))
    T = list(transversals(M))
    unseen = set(T)
    classes = []
    for t in T:
        if t in unseen:
            block = set(images(M, inv, autos, t))
            assert t in block and block <= unseen
            unseen.difference_update(block)
            classes.append(sorted(block))
    assert not unseen
    classes.sort(key=lambda c: (-len(c), c[0]))
    print(group, "automorphisms", len(autos), "transversals", len(T),
          "classes", len(classes), flush=True)
    records = [f"{len(T)} {len(classes)}"]
    # The second point is (0,1), obtained by right multiplication by 1.
    records.append(" ".join(str(M[i][1]) for i in ELEMENTS))
    for block in classes:
        records.append(str(len(block)))
        records.extend(" ".join(map(str, t[1:])) for t in block)
    return "\n".join(records) + "\n"


if __name__ == "__main__":
    groups = ("A4", "D12", "V4xC3")
    checker = Path(__file__).resolve().with_name("latin723")
    for group in sys.argv[1:] or groups:
        if group not in groups:
            raise ValueError(f"expected one of {groups}")
        subprocess.run([checker], input=prepare(group), text=True, check=True)
