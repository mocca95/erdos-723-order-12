"""Positive control for the two-pencil checker on a nonminimal choice in A4."""
import subprocess
from pathlib import Path
from latin723 import ELEMENTS, mul, transversals

if not __debug__:
    raise RuntimeError("Run Python without -O so checks are enabled")



def main():
    M = [[mul("A4", i, j) for j in ELEMENTS] for i in ELEMENTS]
    T = list(transversals(M))
    first = (0, 2, 3, 1, 4, 5, 6, 7, 9, 8, 11, 10)
    T.remove(first)
    T.insert(0, first)
    # Force just this line in the first pencil. Ignore all normalizations.
    data = [f"{len(T)} 1", " ".join(str(M[i][1]) for i in ELEMENTS), str(len(T))]
    data.extend(" ".join(map(str, t[1:])) for t in T)
    checker = Path(__file__).resolve().with_name("latin723")
    result = subprocess.run([checker], input="\n".join(data) + "\n",
                            capture_output=True, text=True)
    if result.returncode != 1 or "pencils 720, surviving 1," not in result.stdout:
        raise RuntimeError((result.returncode, result.stdout, result.stderr))
    print("A4 positive control", result.stdout.strip())
    P = [T[int(i)] for i in result.stderr.split()[1:]]
    assert len(P) == 10 and P[0] == first
    check_pencil(P, M, 0)
    # Recover the second pencil independently via ordinary sets of cells.
    links = []
    for t in T:
        s = tuple(M[c][1] for c in t)
        if all(sum(a == b for a, b in zip(s, p)) <= 1 for p in P):
            links.append(s)
    Q = next(partners([], links))
    check_pencil(Q, M, 1)
    print("Two pencils verified by direct intersections and coverage")


def partners(chosen, available):
    if len(chosen) == 10:
        yield chosen
        return
    for i, t in enumerate(available):
        remaining = [u for u in available[i+1:]
                     if all(t[r] != u[r] for r in range(1,12))]
        yield from partners(chosen + [t], remaining)


def check_pencil(pencil, M, center_column):
    full = set(ELEMENTS)
    covered = set()
    for t in pencil:
        assert set(t) == full and t[0] == center_column
        assert {M[i][t[i]] for i in ELEMENTS} == full
        covered.update(enumerate(t[1:], 1))
    assert covered == {(i, j) for i in range(1,12) for j in ELEMENTS
                       if j != center_column and M[i][j] != center_column}


if __name__ == "__main__":
    main()
