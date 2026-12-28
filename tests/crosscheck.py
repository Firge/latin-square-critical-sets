"""Cross-check core packing against full, unrestricted 9x9 pair-cover DFS.
Deliberately avoids using the decomposition into interior triangles.
"""
from pathlib import Path
from itertools import product
from random import Random
import subprocess,sys,time
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'src'))
from pilot import solve
from normalize import canonical_lines

def check(ok,msg):
    if not ok:raise RuntimeError(msg)

def triples(x,y,z):
    return [(x,y),(y,z),(z,x)]

def key_to_edges(key,centre):
    out=[]
    for p in range(3):
        m=int(key[16*p:16*p+16],16)
        out.append({(i,j) for i in range(9) for j in range(9)
          if (i==8 and j==8 and not centre) or ((i==8)!=(j==8)) or (i<8 and j<8 and (m>>(8*i+j))&1)})
    return out

def raw(edges,extra=None):
    e=[x.copy() for x in edges]
    if extra:
        for i,k in enumerate(triples(*extra)):e[i].add(k)
    cells=sorted(e[0])
    rows=[sum(1<<z for z,r in e[2] if r==i) for i in range(9)]
    cols=[sum(1<<z for c,z in e[1] if c==i) for i in range(9)]
    def dfs(k):
        if k==len(cells):return 1
        best=10
        for j in range(k,len(cells)):
            r,c=cells[j]
            mask=rows[r]&cols[c]
            if extra and (r,c)==extra[:2]:mask&=~(1<<extra[2])
            d=mask.bit_count()
            if d<best:
                b,jj,rr,cc,best=mask,j,r,c,d
                if d<=1:break
        cells[jj],cells[k]=cells[k],cells[jj]
        count=0
        while b:
            bit=b&-b;b-=bit
            rows[rr]^=bit;cols[cc]^=bit
            count+=dfs(k+1)
            rows[rr]^=bit;cols[cc]^=bit
            if count>=2 or (extra and count):break
        cells[jj],cells[k]=cells[k],cells[jj]
        return min(count,2)
    return dfs(0)

def variants(rng):
    # A mix of genuine examples, perturbations by one or two deletions
    # and controlled switches preserving every degree of a bipartite graph.
    samples=[canonical_lines(''.join((ROOT/'data'/(s+'.txt')).read_text().split())) for s in ('hit48','bean47')]
    hits=[l.split()[-1] for l in (ROOT/'logs/aligned.log').read_text().splitlines() if l.startswith('HIT ')]
    samples+=rng.sample(hits,5)
    keys=set()
    for s in samples:
        full=solve(s)[0][0]
        for j in range(6):
            E=[set(product(range(8),repeat=2)) for p in range(3)]
            for i,z in enumerate(s):
                if z!='.':
                    for p,item in enumerate(triples(i//9,i%9,int(z))):
                        E[p].remove(item)
            if j in (1,2):
                for i in rng.sample([i for i,z in enumerate(s) if z!='.'],j):
                    for p,item in enumerate(triples(i//9,i%9,int(full[i]))):
                        E[p].add(item)
            if j in (3,4):
                i=rng.choice([i for i,z in enumerate(s) if z=='.' and max(i//9,i%9,int(full[i]))<8])
                for p,item in enumerate(triples(i//9,i%9,int(full[i]))):
                    E[p].remove(item)
            if j>=4:
                for _ in range(2):
                    a=rng.choice(E)
                    while True:
                        (x,y),(u,v)=rng.sample(sorted(a),2)
                        if (x,v) not in a and (u,y) not in a:
                            a.remove((x,y));a.remove((u,v))
                            a.add((x,v));a.add((u,y));break
            keys.add(''.join('%016x'%sum(1<<(8*i+j) for i,j in e) for e in E))
    for _ in range(24):
        mats=[]
        for _ in range(3):
            while True:
                perm=rng.sample(range(8),8)
                if all(i!=j for i,j in enumerate(perm)):break
            mats.append(sum((1<<(8*i+j))+(1<<(9*i)) for i,j in enumerate(perm)))
        keys.add(''.join('%016x'%m for m in mats))
    return sorted(keys)

def main():
    start=time.monotonic();rng=Random(9122548)
    keys=variants(rng)
    for centre in (False,True):
        cmd=['build/core','details']+(['centre'] if centre else [])
        res=subprocess.check_output(cmd,input='\n'.join(keys)+'\n',text=True,cwd=ROOT)
        counts=[0,0,0];tested=0;hits=0
        for key,row in zip(keys,res.splitlines(),strict=True):
            f=row.split()
            check(f[0]==key,'wrong key')
            E=key_to_edges(key,centre)
            k=raw(E)
            counts[k]+=1
            check(k==int(f[1]),f'uniqueness mismatch {centre} {key} {k} {f[1]}')
            if k!=1:continue
            if f[8]!='-':
                hits+=1
                check(len(solve(f[8])[0])==1,'wrong complement completion')
            mask=bytes.fromhex(f[10])
            for t in product(range(8),repeat=3):
                if any(k in E[i] for i,k in enumerate(triples(*t))):continue
                ok=raw(E,t)
                tested+=1
                check(ok==(mask[8*t[0]+t[1]]>>t[2])&1,f'extension mismatch {key} {t}')
        print(f'seed=9122548 centre_clue={centre} cases={len(keys)} counts_0_1_2plus={counts} admissibility_probes={tested} exact_covers={hits} cumulative_seconds={time.monotonic()-start:.3f}')
if __name__=='__main__':main()
