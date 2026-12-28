from itertools import product
import sys
def triples(x,y,z):
    return [(x,y),(y,z),(z,x)]

def raw(edges,extra=None):
    e=[x.copy() for x in edges]
    if extra:
        for i,k in enumerate(triples(*extra)):e[i].add(k)
    cells=sorted(e[0])
    rows=[sum(1<<z for z,r in e[2] if r==i) for i in range(n)]
    cols=[sum(1<<z for c,z in e[1] if c==i) for i in range(n)]
    def dfs(k):
        if k==len(cells):return 1
        best=n+1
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

def exact(index,need):
    if not need:return True
    p=min(need,key=lambda e:len(index[e]))
    for tri in index[p]:
        if tri<=need and exact(index,need-tri):return True
    return False

count=0
for line in sys.stdin:
    if not line.startswith('AUDIT '):continue
    _,key,valid,hall=line.split()
    m=9;n=m+1
    E=[{(i,j) for i,j in product(range(n),repeat=2)
        if m in (i,j) or key[p*m*m+i*m+j]=='1'} for p in range(3)]
    assert raw(E)==1
    index={(p,e):[] for p in range(3) for e in set(product(range(m),repeat=2))-E[p]}
    good=0
    for t in product(range(m),repeat=3):
        tri=frozenset(enumerate(triples(*t)))
        if tri<=index.keys() and raw(E,t):
            good+=1
            for edge in tri:index[edge].append(tri)
    assert good==int(valid) and all(index.values())
    assert not exact(index,set(index))
    count+=1
    print(count,good,'excluded',flush=True)
assert count==89
