"""Canonicalize aligned degree-two packings under simultaneous relabelling and part permutation."""
from itertools import permutations
import sys
def canonical(s):
    n=9
    # Diagonal edges represent the three exterior matchings.
    E=[{(i,j) for i in range(8) for j in range(8) if i!=j or i==7} for _ in range(3)]
    def pairs(t):return list(zip(t,t[1:]+t[:1]))
    for k,v in enumerate(s):
        if v!='.':
            for e,q in zip(E,pairs((k//n,k%n,int(v)))):e.remove(q)
    def cover(b):
        if not E[0]:return b
        i,j=min(E[0])
        for k in range(8):
            t=(i,j,k);p=pairs(t)
            if all(q in e for e,q in zip(E,p)):
                for e,q in zip(E,p):e.remove(q)
                r=cover(b+[t])
                if r:return r
                for e,q in zip(E,p):e.add(q)
    pack=cover([])
    def names():
        for perm in permutations(range(3)):
            B=[tuple(t[i] for i in perm) for t in pack]
            for t in B:
                if t[0]!=7:continue
                names=[7,t[1],t[2]]
                for i in names:
                    if i==7:continue
                    for p in range(3):
                        u,=[a for a in B if a[p]==i]
                        for x in u:
                            if x not in names:names.append(x)
                assert len(names)==8
                yield tuple(sorted(tuple(names.index(x) for x in a) for a in B))
    return min(names())
seen=set()
for line in sys.stdin:
    if line.startswith('HIT '):
        s=line.split()[-1];k=canonical(s)
        if k not in seen:print(s);seen.add(k)
