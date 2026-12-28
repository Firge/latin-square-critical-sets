"""Generate DIMACS and an ASCII LRAT (RUP-only) refutation.

This module does not call the search kernel or the enumeration program.
Variable 1+n*n*r+n*c+s denotes the triple (r,c,s).
"""
from pathlib import Path
from itertools import combinations
from collections import defaultdict,deque
import json,sys

def clauses(n,s,L):
    def x(i,j,k):return 1+(i*n+j)*n+k
    def exactly_one(ids):
        yield tuple(ids)
        for a,b in combinations(ids,2):yield (-a,-b)
    for i in range(n):
        for j in range(n):
            yield from exactly_one([x(i,j,k) for k in range(n)])
            yield from exactly_one([x(i,k,j) for k in range(n)])
            yield from exactly_one([x(k,i,j) for k in range(n)])
    for i,a in enumerate(s):
        if a!='.':yield (1+i*n+int(a,11),)
    yield tuple(-(1+i*n+int(a,11)) for i,a in enumerate(L))

class Prover:
    def __init__(self,cnf):
        self.cnf=[None]+list(cnf)
        self.index=defaultdict(list)
        self.units=[]
        self.lines=[]
        for i,c in enumerate(self.cnf[1:],1):
            if len(c)==1:self.units.append((c[0],i))
            for z in c:self.index[z].append(i)
    def propagate(self,assumptions):
        # Record reasons and slice the implication graph back from conflict.
        trail={a:0 for a in assumptions}
        queue=deque(self.units+[(a,0) for a in assumptions])
        def conflict(idx):
            used=set()
            stack=[idx]
            while stack:
                k=stack.pop()
                if k in used:continue
                used.add(k)
                for z in self.cnf[k]:
                    h=trail.get(-z,0)
                    if h:stack.append(h)
            return [r for r in trail.values() if r and r in used]+[idx]
        while queue:
            a,r=queue.popleft()
            if r:
                if a in trail:continue
                if -a in trail:return trail,conflict(r)
                trail[a]=r
            for i in self.index[-a]:
                cl=self.cnf[i]
                if any(z in trail for z in cl):continue
                w=[z for z in cl if -z not in trail]
                if not w:return trail,conflict(i)
                if len(w)==1:queue.append((w[0],i))
        return trail,None
    def derive(self,decisions=()):
        truth,hints=self.propagate(decisions)
        if hints is None:
            # Positive domain clauses give a useful short first branch.
            best=None
            for cl in self.cnf[1:]:
                if any(x in truth for x in cl):continue
                w=[x for x in cl if -x not in truth]
                if len(w)<2:raise RuntimeError('incomplete propagation')
                if best is None or (w[0]<0,len(w))<(best[0]<0,len(best)):best=w
                if w[0]>0 and len(w)==2:break
            if best is None:raise ValueError('SAT: an alternative completion exists')
            q=abs(best[0])
            hints=[self.derive(decisions+(q,)),self.derive(decisions+(-q,))]
        i=len(self.cnf)+len(self.lines)
        self.lines.append((i,tuple(-a for a in decisions),hints))
        return i

def produce(d):
    w=json.loads((d/'witness.json').read_text())
    n=w['n']
    cnf=list(clauses(n,w['grid'],w['latin']))
    p=Prover(cnf)
    p.derive()
    def line(v):return ' '.join(map(str,(*v,0)))+'\n'
    (d/'alternative.cnf').write_text(f'p cnf {n**3} {len(cnf)}\n'+''.join(line(cl) for cl in cnf))
    (d/'unique.lrat').write_text(''.join(line([i,*cl,0,*h]) for i,cl,h in p.lines))
    (d/'unique.drat').write_text(''.join(line(cl) for _,cl,_ in p.lines))
    print(d, 'vars',n**3,'clauses',len(cnf),'RUP additions',len(p.lines),'hints',sum(len(h) for i,c,h in p.lines))
if __name__=='__main__':
    for folder in sys.argv[1:]:produce(Path(folder))
