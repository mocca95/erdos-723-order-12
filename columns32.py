from itertools import product, permutations, combinations
from collections import Counter

def minus(x):
    return tuple((-a)%3 for a in x)
def dot(x,y):
    return sum(a*b for a,b in zip(x,y))%3
def vec(x):
    return min(x,minus(x))
def projective(r):
    return [p for p in product(range(3),repeat=r) if p < minus(p)]

dp=projective(3)
ep=projective(4)
planes=[[i for i,p in enumerate(dp) if not dot(p,q)] for q in dp]
def maps():
    for a,b,c in permutations(dp,3):
        for s,t in product([1,-1],repeat=2):
            cols=(a,tuple(x*s%3 for x in b),tuple(x*t%3 for x in c))
            dest=tuple(tuple(dot(p,row) for row in zip(*cols)) for p in dp)
            if (0,0,0) in dest:continue
            yield tuple(dp.index(vec(x)) for x in dest),tuple((1 if x==vec(x) else 2) for x in dest)

# Choose the six light lines through the marked point, modulo PGL(3,3).
def projections():
    G=list(maps())
    assert len(set(m for m,s in G))==5616
    seen=set()
    for cols in combinations(range(13),6):
        mult=tuple(3-sum(i in planes[j] for j in cols) for i in range(13))
        if min(mult)<0 or mult in seen:continue
        stab=[]
        for m,s in G:
            v=tuple(mult[i] for i in m)
            seen.add(v)
            if v==mult:stab.append((m,s))
        print('projection',mult,len(stab),flush=True)
        yield mult,stab
    print(len(seen),'admissible')

# z -> sign*z + a(p), followed by projective normalization.
def lifts():
    for m,stab in projections():
        choices=[list(combinations(range(3),k)) for k in m]
        seen=set()
        hits=kept=0
        vals=[[dot(q,p) for p in dp] for q in product(range(3),repeat=3)]
        for z in product(*choices):
            if not all(sum(t in w for t,w in zip(a,z)) in [4,7] for a in vals):continue
            hits+=1
            if z in seen:continue
            kept+=1
            for act,s in stab:
                for a in vals:
                    for sign in [1,-1]:
                        out=[None]*13
                        for i,j in enumerate(act):
                            out[j]=tuple(sorted(s[i]*(sign*x+a[i])%3 for x in z[i]))
                        seen.add(tuple(out))
            yield [(0,0,0,1)]+[p+(x,) for p,h in zip(dp,z) for x in h]
        print('lifts',hits,kept,len(seen),flush=True)
        assert len(seen)==hits


# Cover every pair once with admissible zero-sum blocks.
def designs(S):
    U=S+list(map(minus,S))
    supports=[sum(1<<i for i,x in enumerate(U) if dot(x,f)) for f in ep]
    assert Counter(map(int.bit_count,supports))=={18:16,24:24}
    small=[w for w in supports if w.bit_count()==18]
    by_pair={q:set() for q in combinations(range(32),2)}
    rows=[]
    for k in (2,3,4):
        for q in combinations(range(32),k):
            if any(sum(U[i][j] for i in q)%3 for j in range(4)):continue
            bits=sum(1<<i for i in q)
            if k==4 and any(w & bits == bits for w in small):continue
            R=set(combinations(q,2))
            for p in R:by_pair[p].add(len(rows))
            rows.append((bits,R))
    def go(left,cands,ch):
        if not left:
            yield sorted(ch,key=lambda b:(b.bit_count(),b))
            return
        pivot=min(left,key=lambda x:len(by_pair[x]&cands))
        for j in sorted(cands&by_pair[pivot]):
            bits,R=rows[j]
            yield from go(left-R,cands-set.union(*(by_pair[r] for r in R)),ch+[bits])
    yield from go(set(by_pair),set(range(len(rows))),[])


def cases():
    for i, S in enumerate(lifts()):
        for j, blocks in enumerate(designs(S)):
            assert Counter(b.bit_count() for b in blocks) == {2:16,3:64,4:48}
            yield i, j, [tuple(k for k in range(32) if b>>k&1) for b in blocks]
