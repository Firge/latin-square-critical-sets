"""Independent exact enumeration with row/column set constraints (stdlib only)."""
import json
from pathlib import Path
def check(w):
    n=w['n']; assert n==9
    symbols=set(str(i) for i in range(n))
    puzzle=w['grid']; target=w['latin']; alts=w['alternatives']; clues=[(k,int(t)) for k,t in enumerate(puzzle) if t!='.']
    assert len(puzzle)==n*n and len(clues)==48 and len(alts)==len(clues)
    assert w['clues']==[[k//n,k%n,v] for k,v in clues]
    def valid(s):
        return len(s)==n*n and all(set(s[n*i:n*i+n])==symbols and set(s[i::n])==symbols for i in range(n))
    assert valid(target) and all(int(target[k])==v for k,v in clues)
    for (k,v),a in zip(clues,alts):
        assert valid(a) and a[k]!=str(v) and all(a[j]==str(u) for j,u in clues if j!=k)
    # This traversal is independent of the worker's CNF, exact-cover and graph algorithm.
    board=list(puzzle); row=[set() for _ in range(n)]; col=[set() for _ in range(n)]
    for k,v in clues:
        s=str(v); r,c=divmod(k,n); assert s not in row[r] and s not in col[c]; row[r].add(s);col[c].add(s)
    nodes=0; sols=[]
    def visit():
        nonlocal nodes
        nodes+=1
        k=None; available=symbols
        for j,s in enumerate(board):
            if s!='.':continue
            r,c=divmod(j,n); candidates=symbols-row[r]-col[c]
            if not candidates:return
            if k is None or len(candidates)<len(available):
                k,available=j,candidates
                if len(candidates)==1:break
        if k is None:
            sols.append(''.join(board));return
        r,c=divmod(k,n)
        for s in sorted(available):
            board[k]=s;row[r].add(s);col[c].add(s)
            visit()
            row[r].remove(s);col[c].remove(s);board[k]='.'
    visit()
    assert sols==[target],f'found {len(sols)} completions'
    print(f'PASS: {len(clues)} clues, {len(sols)} full completion, {len(alts)} deletion witnesses, {nodes} search nodes')
if __name__=='__main__':
    check(json.loads((Path(__file__).resolve().parent/'results/hit48/witness.json').read_text()))
