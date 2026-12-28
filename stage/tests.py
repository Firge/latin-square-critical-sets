from pilot import solve,certify,parse
from check import check
from sat import clauses
from pathlib import Path
import json,subprocess,copy
def reject(f):
    try:f()
    except (AssertionError,ValueError):return
    raise RuntimeError('accepted corruption')
for n in range(3,12):
    L=''.join('0123456789A'[(r+c)%n] for r in range(n) for c in range(n))
    if n<=8:
        s=L
        for i in range(len(s)):
            t=s[:i]+'.'+s[i+1:]
            if len(solve(t)[0])==1:s=t
        check(certify(s))
    assert solve('.'+L[1:])[0]==[L]
    assert max(abs(x) for cl in clauses(n,L,L) for x in cl)==n**3
    reject(lambda:solve(L[0]+L[0]+L[2:]))
for folder in ['results/hit48','stage/62','stage/78','stage/79','stage/lift62','stage/bridge62']:
    w=json.loads(Path(folder,'witness.json').read_text())
    check(w)
    out=subprocess.check_output(['build/run'+str(w['n']-1)],input=w['grid'],text=True).split()
    assert out[0:2]==['1','0'] and out[3]=='1'
    assert ''.join(x if x!='.' else y for x,y in zip(w['grid'],out[-1]))==w['latin']
    for key in ['grid','latin','alternatives','clues']:
        b=copy.deepcopy(w)
        if key=='alternatives':b[key][0]=w['latin']
        elif key=='clues':b[key][0][2]=-1
        else:b[key]='X'+b[key][1:]
        reject(lambda:check(b))
print('PASS small orders, encoding, reconstruction and corruptions')
