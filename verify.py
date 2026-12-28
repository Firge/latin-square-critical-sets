#!/usr/bin/env python3
"""Stand-alone witness, CNF, ASCII LRAT (RUP subset) and DRUP checker.

Python 3.10+ standard library only. Does not import any search or proof code.
"""
from collections import Counter,defaultdict
from itertools import combinations
from pathlib import Path
import argparse,json,sys

def require(test,why):
    if not test:raise ValueError(why)

def pairs(items):
    result={}
    for k,v in items:
        require(k not in result,'duplicate JSON field')
        result[k]=v
    return result

def validate(w):
    require(set(w)=={'n','grid','latin','clues','alternatives'},'unexpected witness fields')
    n=w['n']
    require(type(n)==int and 2<=n<=10,'order')
    alphabet=set('0123456789'[:n])
    def latin(L):
        require(type(L)==str and len(L)==n*n and set(L)==alphabet,'square size/alphabet')
        for i in range(n):
            require(set(L[i*n:(i+1)*n])==alphabet,'row')
            require(set(L[i::n])==alphabet,'column')
    L=w['latin']
    latin(L)
    s=w['grid']
    require(type(s)==str and len(s)==n*n and set(s)<=alphabet|{'.'},'puzzle syntax')
    C=[i for i,v in enumerate(s) if v!='.']
    require(all(s[i]==L[i] for i in C),'puzzle vs Latin square')
    cl=w['clues']
    require(type(cl)==list and all(type(t)==list and all(type(z)==int for z in t) for t in cl),'clue types')
    require(cl==[[i//n,i%n,int(s[i])] for i in C],'clue list')
    A=w['alternatives']
    require(type(A)==list and len(A)==len(C),'wrong number of alternatives')
    for i,B in zip(C,A):
        latin(B)
        require(B[i]!=L[i],'deletion not witnessed')
        require(all(B[j]==s[j] for j in C if j!=i),'another clue changed')
    return n,len(C)

def check_formula(src,w):
    # Reconstruct the expected MULTISET by grouping the variable IDs
    # according to each of their three projections. The generator instead
    # loops over (i,j) and directly computes the triples in each line.
    n=w['n'];m=n**3
    lines=src.splitlines()
    require(bool(lines),'missing DIMACS')
    head=lines[0].split()
    require(len(head)==4 and head[:2]==['p','cnf'] and int(head[2])==m,'DIMACS header')
    cnf=[]
    for line in lines[1:]:
        c=list(map(int,line.split()))
        require(c and c[-1]==0 and all(0<abs(a)<=m for a in c[:-1]),'bad literal in CNF')
        cnf.append(tuple(c[:-1]))
    require(len(cnf)==int(head[3]),'clause count')
    groups=defaultdict(list)
    units=[];block=[]
    for id in range(1,m+1):
        cell,symbol=divmod(id-1,n)
        row,col=divmod(cell,n)
        groups[0,row,col].append(id)
        groups[1,row,symbol].append(id)
        groups[2,col,symbol].append(id)
        if str(symbol)==w['grid'][cell]:units.append((id,))
        if str(symbol)==w['latin'][cell]:block.append(-id)
    expected=Counter(units+[tuple(sorted(block))])
    for g in groups.values():
        expected[tuple(g)]+=1
        for i,j in combinations(g,2):expected[-j,-i]+=1
    require(Counter(tuple(sorted(c)) for c in cnf)==expected,'wrong Latin encoding, units or block')
    return cnf

def check_proof(cnf,lrat,drat,nvars):
    # Strict forward checking of LRAT additions with positive hints.
    # No deletions, RAT steps, solver output messages or implicit axioms.
    db=[None]+list(cnf)
    additions=[]
    for line in lrat.splitlines():
        require(not additions or additions[-1],'data after empty clause')
        row=list(map(int,line.split()))
        require(len(row)>=4 and row[0]==len(db) and row.count(0)==2 and row[-1]==0,'LRAT syntax/id')
        j=row.index(0)
        clause=tuple(row[1:j]);hints=row[j+1:-1]
        require(hints and all(1<=h<len(db) for h in hints),'invalid LRAT hints')
        require(len({abs(a) for a in clause})==len(clause) and all(1<=abs(a)<=nvars for a in clause),'bad derived clause')
        truth={-x for x in clause}
        for pos,h in enumerate(hints):
            parent=db[h]
            require(not truth.intersection(parent),'satisfied clause used as reason')
            remain=[x for x in parent if -x not in truth]
            if pos+1==len(hints):
                require(not remain,'last hint does not conflict')
            else:
                require(len(remain)==1,'non-unit hint')
                truth.add(remain[0])
        db.append(clause);additions.append(clause)
    require(additions and not additions[-1],'no empty clause')
    # The independent DRAT file must contain exactly these RUP additions.
    require([tuple(map(int,x.split())) for x in drat.splitlines()]==[c+(0,) for c in additions],'DRAT differs from LRAT')
    return len(additions)

def count_completions(s,n):
    # Independent exhaustive enumeration with the original 9x9 grid.
    # No designated special vertices, no planted Latin square, no SAT.
    digits=set(map(str,range(n)))
    rows=[digits-set(s[r*n:r*n+n]) for r in range(n)]
    cols=[digits-set(s[c::n]) for c in range(n)]
    holes={(i//n,i%n) for i,x in enumerate(s) if x=='.'}
    def rec():
        if not holes:return 1
        r,c=min(holes,key=lambda rc:(len(rows[rc[0]]&cols[rc[1]]),rc))
        holes.remove((r,c));total=0
        for k in rows[r]&cols[c]:
            rows[r].remove(k);cols[c].remove(k)
            total+=rec()
            rows[r].add(k);cols[c].add(k)
        holes.add((r,c))
        return total
    return rec()

def verify(path,enumerate_all=True,expected=None):
    def read(name):return (path/name).read_text(encoding='ascii')
    w=json.loads(read('witness.json'),object_pairs_hook=pairs)
    n,k=validate(w)
    if expected is not None:require((n,k)==expected,'unexpected order or size')
    cnf=check_formula(read('alternative.cnf'),w)
    steps=check_proof(cnf,read('unique.lrat'),read('unique.drat'),n**3)
    if enumerate_all:require(count_completions(w['grid'],n)==1,'alternative found by enumeration')
    print(f'PASS {path}  order={n}  clues={k}  alternatives={k}  CNF={len(cnf)}  LRAT(RUP)={steps}  full_enumeration={enumerate_all}')
    return n,k

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('paths',nargs='*',type=Path)
    parser.add_argument('--no-enumeration',action='store_true',help='check LRAT and alternatives only')
    args=parser.parse_args()
    base=Path(__file__).resolve().parent
    try:
        if args.paths:
            for d in args.paths:verify(d,not args.no_enumeration)
        else:
            verify(base/'results'/'hit48',not args.no_enumeration,(9,48))
    except (ValueError,TypeError,KeyError,OSError) as exc:
        sys.exit(f'FAIL {exc}')
