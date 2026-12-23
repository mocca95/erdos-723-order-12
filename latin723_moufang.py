"""Optional additional test for the nonassociative Moufang loop M(S3,2)."""
from itertools import permutations, product
from pathlib import Path
import subprocess
from latin723 import ELEMENTS, transversals


def multiply(x, y):
    def p(a, b):
        return (a % 3 + (-1) ** (a // 3) * (b % 3)) % 3 + 3 * (a // 3 ^ b // 3)

    def inv(a):
        return (-(-1) ** (a // 3) * (a % 3)) % 3 + 3 * (a // 3)

    i, j = x // 6, y // 6
    a, b = x % 6, y % 6
    if not i:
        return p(a,b) if not j else 6+p(b,a)
    return 6+p(a,inv(b)) if not j else p(inv(b),a)


M = [[multiply(i, j) for j in ELEMENTS] for i in ELEMENTS]
assert all(M[0][i] == M[i][0] == i for i in ELEMENTS)
assert all(M[M[x][y]][M[z][x]] == M[x][M[M[y][z]][x]]
           for x,y,z in product(ELEMENTS, repeat=3))
assert any(M[M[x][y]][z] != M[x][M[y][z]] for x,y,z in product(ELEMENTS,repeat=3))
assert all(set(row) == set(ELEMENTS) for row in M + list(zip(*M)))

# All proposed transformations of the cells are checked directly.
# Verify that each is a permutation of the cells and preserves the 36 lines.
cells = list(product(ELEMENTS, repeat=2))
lines = {frozenset((i,j) for i,j in cells if (i,j,M[i][j])[k] == v)
         for k in range(3) for v in ELEMENTS}


def checked(f):
    perm = {c:f(*c) for c in cells}
    assert set(perm.values()) == set(cells)
    assert {frozenset(perm[c] for c in line) for line in lines} == lines
    return perm


inv = [row.index(0) for row in M]
actions = []
for a in ELEMENTS:
    operations = [M[a], [r[a] for r in M], [M[M[inv[a]][x]][inv[a]] for x in ELEMENTS]]
    for k in range(3):
        actions.append(checked(lambda x,y: (operations[k][x], operations[(k+1)%3][y])))
for i,j,k in permutations(range(3)):
    def flip(x,y):
        t = (x,y,inv[M[x][y]])
        return (t[i],t[j]) if j == (i+1)%3 else (inv[t[i]],inv[t[j]])
    actions.append(checked(flip))

T = list(transversals(M))
remaining = set(T)
blocks = []


def apply(t,f):
    out = [None] * 12
    for i,c in enumerate(t):
        j,d = f[i,c]
        out[j] = d
    return tuple(out)


for t in T:
    if t not in remaining:
        continue
    orbit = {t}
    frontier = [t]
    for v in frontier:
        for f in actions:
            u = apply(v,f)
            if u not in orbit:
                orbit.add(u)
                frontier.append(u)
    block = [t for t in orbit if t[0] == 0]
    assert set(block) <= remaining
    remaining.difference_update(block)
    blocks.append(sorted(block))

assert not remaining
blocks.sort(key=lambda c:(-len(c),c[0]))
print('block sizes', [len(c) for c in blocks],flush=True)

# Move (0,0) to (0,3) by a product of two checked row/column permutations.
move = next({c:g[f[c]] for c in cells} for f in actions[:36] for g in actions[:36]
            if g[f[0,0]] == (0,3))
row_move = [move[i,0][0] for i in ELEMENTS]
col_move = [move[0,i][1] for i in ELEMENTS]
assert all(move[i,j] == (row_move[i],col_move[j]) for i,j in cells)
records = [f"{len(T)} {len(blocks)}",
           " ".join(map(str,row_move)), " ".join(map(str,col_move))]
for block in blocks:
    records.append(str(len(block)))
    records.extend(" ".join(map(str, t[1:])) for t in block)
checker = Path(__file__).resolve().with_name("latin723_moufang")
subprocess.run([checker], input="\n".join(records) + "\n", text=True, check=True)
