"""Generate or expand the supplementary, shared-certificate catalogue."""
import argparse,csv,json,itertools
from pathlib import Path
from pilot import solve
from sat import Prover,clauses,produce
from time import monotonic

root=Path(__file__).resolve().parents[1]
def need(test,why):
    if not test:raise RuntimeError(why)
def triples(a):
    return [(i//9,i%9,int(z)) for i,z in enumerate(a) if z!='.']
def project(t):
    x,y,z=t
    return ((0,x,y),(1,y,z),(2,z,x))
def grid(T):
    a=['.']*81
    for x,y,z in T:
        need(a[9*x+y]=='.','overlap')
        a[9*x+y]=str(z)
    return ''.join(a)
def elem_name(t):return ''.join(map(str,t))

def completion(E,forbid):
    # Direct residual pair search. E contains the edges of the holes plus
    # those of the one clue removed, on all three parts of order nine.
    cells=[(x,y) for p,x,y in sorted(E) if p==0]
    row=[0]*9;col=[0]*9
    for p,x,y in E:
        if p==1:col[x]|=1<<y
        if p==2:row[y]|=1<<x
    a=['.']*81
    r,c,k=forbid
    def dfs(i):
        if i==len(cells):return ''.join(a)
        best=10
        for j in range(i,len(cells)):
            x,y=cells[j]
            m=row[x]&col[y]
            if x==r and y==c:m&=~(1<<k)
            d=m.bit_count()
            if d<best:
                best,at,b,u,v=d,j,m,x,y
                if d<=1:break
        cells[i],cells[at]=cells[at],cells[i]
        while b:
            z=b&-b;b^=z
            row[u]^=z;col[v]^=z
            a[9*u+v]=str(z.bit_length()-1)
            ans=dfs(i+1)
            if ans:return ans
            row[u]^=z;col[v]^=z
        cells[i],cells[at]=cells[at],cells[i]
        return None
    return dfs(0)

def all_covers(edges,allowed):
    possible={e:set() for e in edges}
    for t in allowed:
        for e in project(t):possible[e].add(t)
    def generate(chosen):
        if not possible:
            yield grid(chosen);return
        e=min(possible,key=lambda q:(len(possible[q]),q))
        for t in sorted(possible[e]):
            erased={p:possible.pop(p) for p in project(t)}
            gone=[]
            for t0 in set.union(*erased.values()):
                for p in project(t0):
                    if p in possible:
                        possible[p].remove(t0)
                        gone.append((p,t0))
            yield from generate(chosen+[t])
            for p,t0 in gone:possible[p].add(t0)
            possible.update(erased)
    return list(generate([]))

def automorphisms(H):
    T={t for t in triples(H) if 8 not in t}
    for p in itertools.permutations(range(3)):
        u=[tuple(t[i] for i in p) for t in T]
        for q in itertools.permutations(range(7)):
            b=q+(7,8)
            if all((b[x],b[y],b[z]) in T for x,y,z in u):yield p,b

def build():
    start=monotonic();catalog=[]
    ALL=set(itertools.product(range(3),range(9),range(9)))
    for rec in csv.DictReader((root/'results/classes.csv').read_text().splitlines()):
        example=rec['example']
        sols=solve(example)[0]
        need(len(sols)==1,'bad class example')
        L=sols[0]
        H=''.join(v if a=='.' else '.' for a,v in zip(example,L))
        E=set().union(*(project(t) for t in triples(H)))
        candidates={}
        for t in itertools.product(range(8),repeat=3):
            edges=set(project(t))
            if E&edges:continue
            B=completion(E|edges,t)
            if B:candidates[t]=B
        need(len(candidates)==int(rec['admissible']),'probe count')
        solutions=all_covers(ALL-E,candidates)
        need(len(solutions)==int(rec['solutions']),'cover count')
        aut=list(automorphisms(H))
        need(len(aut)==int(rec['stabilizer']),'group order')
        def representative(board):
            ts=triples(board)
            return min(grid([tuple(q[t[i]] for i in p) for t in ts]) for p,q in aut)
        orbits=sorted({representative(a) for a in solutions})
        need(len(orbits)==int(rec['orbits']) and orbits[0]==example,'orbit count')
        # One full Latin CNF proof suffices per group: the set of occupied pairs
        # and, hence, every possible filling of the holes are identical.
        cnf=list(clauses(9,example,L))
        prover=Prover(cnf);prover.derive()
        proof=''.join(' '.join(map(str,[i,*c,0,*h,0]))+'\n' for i,c,h in prover.lines)
        keys={t for a in orbits for t in triples(a)}
        catalog.append(dict(id=int(rec['class']),holes=H,grids=orbits,
            alternatives={elem_name(t):candidates[t] for t in sorted(keys)},lrat=proof))
        print(rec['class'],len(solutions),len(orbits),len(keys),len(prover.lines),round(monotonic()-start,3),flush=True)
    (root/'results/catalog.json').write_text(json.dumps(catalog,sort_keys=True,separators=(',',':'))+'\n')

def expand(g,index,d):
    group=json.loads((root/'results/catalog.json').read_text())[g-1]
    if g<1 or index<1:raise ValueError('indices start at 1')
    s=group['grids'][index-1]
    def merge(a):return ''.join(x if x!='.' else y for x,y in zip(a,s,strict=True))
    C=triples(s)
    w=dict(n=9,grid=s,latin=merge(group['holes']),clues=C,
        alternatives=[merge(group['alternatives'][elem_name(t)]) for t in C])
    d.mkdir(parents=True,exist_ok=False)
    (d/'witness.json').write_text(json.dumps(w,indent=2)+'\n')
    produce(d)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    q=p.add_subparsers(dest='operation',required=True)
    q.add_parser('build')
    x=q.add_parser('expand')
    x.add_argument('group',type=int);x.add_argument('index',type=int);x.add_argument('directory',type=Path)
    opt=p.parse_args()
    if opt.operation=='build':build()
    else:expand(opt.group,opt.index,opt.directory)
