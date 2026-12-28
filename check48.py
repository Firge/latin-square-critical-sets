"""Small independent check of the eight-tree proof plus the 48 deletions.
No solver, SAT parser, search code or third-party imports.
"""
from pathlib import Path
from itertools import product,combinations
import json

rows = [
  '06 12 03 04 15 23',
  '06 12 24 04 15 23',
  '06 34 03 05 15 23',
  '06 34 24 05 15 26',
  '15 12 03 04 16 23',
  '15 12 24 04 16 23',
  '15 34 03 05 16 23',
  '15 34 24 04 16 26',
]
def check(b):
    if not b:raise ValueError('invalid certificate')

def certify(w):
    s=w['grid']
    check(len(s)==81 and set(s)<=set('01234567.'))
    C=[(i//9,i%9,int(z)) for i,z in enumerate(s) if z!='.']
    check(len(C)==48 and max(max(t) for t in C)<8)
    def projections(t):return [(t[p],t[(p+1)%3]) for p in range(3)]
    def disjoint(t,u):return all(a!=b for a,b in zip(t,u))
    def consider(t):return set(t)-{7}
    E=[set(product(range(8),repeat=2)) for _ in range(3)]
    for t in C:
        for i,pair in enumerate(projections(t)):E[i].remove(pair)
    G={t for t in product(range(8),repeat=3) if all(pair in E[i] for i,pair in enumerate(projections(t)))}
    D={(i,i,i) for i in range(7)}
    X=[(0,7,6),(1,7,5),(2,1,7),(3,4,7),(7,0,3),(7,2,4),(4,5,0),(5,6,1),(6,3,2)]
    check(G==D|set(X) and len(G)==16)
    for i in range(3):check({projections(t)[i] for t in G}==E[i])
    check([(i,j) for i,j in combinations(range(9),2) if not disjoint(X[i],X[j])]==[(0,1),(2,3),(4,5)])
    # For every maximal matching in X choose one edge of a spanning tree
    # inside the set of diagonal labels excluded by each of its six members.
    for picks,line in zip(product((0,1),(2,3),(4,5)),rows,strict=True):
        edges=[tuple(map(int,e)) for e in line.split()]
        for i,edge in zip((*picks,6,7,8),edges,strict=True):
            check(len(set(edge))==2 and set(edge)<=consider(X[i]))
        seen={0}
        for _ in range(6):
            for a,b in edges:
                if a in seen or b in seen:seen.update([a,b])
        check(len(seen)==7)
    def latin(L):
        check(len(L)==81)
        for i in range(9):
            check(set(L[9*i:9*i+9])==set(L[i::9])==set('012345678'))
    L=w['latin'];latin(L)
    check(all(int(L[9*r+c])==k for r,c,k in C))
    check(list(map(list,C))==w['clues'] and w['n']==9)
    for t,B in zip(C,w['alternatives'],strict=True):
        latin(B)
        check([u for u in C if int(B[9*u[0]+u[1]])!=u[2]]==[t])
    print('PASS 16 interior triangles, 8 spanning trees, 48 deletion witnesses')

if __name__=='__main__':
    certify(json.loads((Path(__file__).resolve().parent/'results/hit48/witness.json').read_text()))
