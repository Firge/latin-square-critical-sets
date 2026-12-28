"""Small reference solver. Inputs and outputs are zero-based, row major."""
from math import isqrt
from pathlib import Path
from collections import Counter
import json,sys

def parse(s):
    n=isqrt(len(s))
    if n*n!=len(s) or not 1<=n<=11 or set(s)-set('.0123456789A'[:n+1]):
        raise ValueError('bad grid')
    return n

def solve(s,limit=2):
    n=parse(s)
    full=(1<<n)-1
    R=[full]*n
    C=[full]*n
    a=list(s)
    left=[]
    for i,x in enumerate(a):
        if x=='.':
            left.append(i)
            continue
        r,c=divmod(i,n)
        b=1<<int(x,11)
        if not (R[r]&C[c]&b):
            raise ValueError('duplicate')
        R[r]^=b
        C[c]^=b
    answers=[]
    nodes=0
    def dfs(k):
        nonlocal nodes
        nodes+=1
        if k==len(left):
            answers.append(''.join(a))
            return len(answers)>=limit
        best=n+1
        for j in range(k,len(left)):
            q,t=divmod(left[j],n)
            m=R[q]&C[t]
            d=m.bit_count()
            if d<best:
                best,p,opts,r,c=d,j,m,q,t
                if d<=1: break
        left[k],left[p]=left[p],left[k]
        while opts:
            b=opts&-opts
            opts-=b
            R[r]^=b
            C[c]^=b
            a[left[k]]="0123456789A"[b.bit_length()-1]
            if dfs(k+1):return True
            R[r]^=b
            C[c]^=b
        left[k],left[p]=left[p],left[k]
        return False
    dfs(0)
    return answers,nodes

def certify(s):
    n=parse(s)
    sol,nodes=solve(s)
    if len(sol)!=1: raise ValueError('not unique')
    L=sol[0]
    clues=[]
    witnesses=[]
    for i,x in enumerate(s):
        if x=='.': continue
        t=s[:i]+'.'+s[i+1:]
        alt=next((v for v in solve(t)[0] if v!=L),None)
        if alt is None: raise ValueError(f'redundant clue {i}')
        clues.append([i//n,i%n,int(x,11)])
        witnesses.append(alt)
    print(f'n={n} clues={len(clues)} unique_dfs_nodes={nodes} private_trade_sizes={dict(sorted(Counter(sum(x!=y for x,y in zip(L,M)) for M in witnesses).items()))}')
    return dict(n=n,grid=s,latin=L,clues=clues,alternatives=witnesses)

if __name__=='__main__':
    s=''.join(Path(sys.argv[1]).read_text().split())
    obj=certify(s)
    if len(sys.argv)>2:
        out=Path(sys.argv[2])
        out.mkdir(parents=True,exist_ok=True)
        (out/'witness.json').write_text(json.dumps(obj,indent=2)+'\n')
