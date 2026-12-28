from pilot import solve
from collections import Counter
import json
from pathlib import Path
from itertools import product
def describe(path):
    w=json.loads(Path(path,'witness.json').read_text())
    n=w['n'];m=n-1;L=w['latin'];s=w['grid']
    edges=[set(product(range(m),repeat=2)) for p in range(3)]
    def pairs(t):return list(zip(t,t[1:]+t[:1]))
    for t in w['clues']:
        for e,q in zip(edges,pairs(t)):e.remove(q)
    def components(graph):
        unseen=set(graph);out=[]
        while unseen:
            stack=[unseen.pop()];count=0
            while stack:
                v=stack.pop();count+=1
                for u in graph[v]&unseen:unseen.remove(u);stack.append(u)
            out.append(count)
        return sorted(out)
    net={v:set() for v in range(3*m)}
    print('order',n)
    for p,e in enumerate(edges):
        sub={}
        for i,j in e:
            a=p*m+i;b=(p+1)%3*m+j
            for v,u in [(a,b),(b,a)]:
                net[v].add(u);sub.setdefault(v,set()).add(u)
        print('projection',p,components(sub),'degrees',sorted(map(len,sub.values())))
    ts=[t for t in product(range(m),repeat=3) if all(q in e for e,q in zip(edges,pairs(t)))]
    print('components',components(net),'triangles',len(ts),'packing', [''.join(map(str,t)) for t in ts if int(L[n*t[0]+t[1]],11)==t[2]])
    freq=Counter();counts=[]
    for i,c in enumerate(s):
        if c=='.':continue
        sols,_=solve(s[:i]+'.'+s[i+1:],float('inf'))
        counts.append(len(sols)-1)
        freq[min(sum(x!=y for x,y in zip(a,L)) for a in sols if a!=L)]+=1
    print('alternatives min/max',min(counts),max(counts),'minimum volumes',sorted(freq.items()))
for d in ['results/hit48','stage/62','stage/78','stage/79','stage/lift62','stage/bridge62']:describe(d)
