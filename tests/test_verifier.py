"""Positive, exhaustive small-order and deliberate corruption tests."""
import csv,io,itertools,json,sys,unittest
from pathlib import Path
from copy import deepcopy
ROOT=Path(__file__).resolve().parents[1]
sys.path[:0]=[str(ROOT),str(ROOT/'src')]
import verify as v
from pilot import solve,certify
from sat import Prover,clauses
from contextlib import redirect_stdout

H=ROOT/'results'/'hit48'
w=json.loads((H/'witness.json').read_text())
cnf=(H/'alternative.cnf').read_text()
lr=(H/'unique.lrat').read_text()
dr=(H/'unique.drat').read_text()
F=v.check_formula(cnf,w)

def sat(cnf,truth):
    return all(any((abs(z) in truth)==(z>0) for z in c) for c in cnf)

def model(L,n):
    return {i*n+1+int(x) for i,x in enumerate(L)}

def all_latin(n):
    rows=list(itertools.permutations(map(str,range(n))))
    for a in itertools.product(rows,repeat=n):
        if all(len(set(col))==n for col in zip(*a)):yield ''.join(map(''.join,a))

class Tests(unittest.TestCase):
    def test_examples(self):
        for label,n,k in [('test2',2,1),('test3',3,3),('test4',4,7),('bean47',9,47),('hit48',9,48)]:
            p=ROOT/'results'/label
            with redirect_stdout(io.StringIO()):v.verify(p,expected=(n,k))
            o=json.loads((p/'witness.json').read_text())
            self.assertEqual(''.join((ROOT/'data'/(label+'.txt')).read_text().split()),o['grid'])
            cc=list(csv.reader((p/'deletions.csv').read_text().splitlines()))[1:]
            self.assertEqual(len(cc),k)
            for i,rec in enumerate(cc):
                r,c,s,count,changed=map(int,rec[:5])
                self.assertEqual([r,c,s],o['clues'][i])
                self.assertEqual(rec[5],o['alternatives'][i])
                j=r*n+c
                puzzle=o['grid'][:j]+'.'+o['grid'][j+1:]
                self.assertEqual(v.count_completions(puzzle,n),count+1)
                alts=set(solve(puzzle,float('inf'))[0])-{o['latin']}
                self.assertEqual(min(sum(x!=y for x,y in zip(o['latin'],B)) for B in alts),changed)
                self.assertEqual(sum(x!=y for x,y in zip(o['latin'],rec[5])),changed)
    def test_small_baseline(self):
        # Exhaustive deletion masks, all labelled squares of orders 2 and 3.
        for n,num,k in ((2,2,1),(3,12,3)):
            sq=list(all_latin(n));self.assertEqual(len(sq),num)
            maximum=0
            for L in sq:
                for mask in range(1<<(n*n)):
                    s=''.join(a if mask>>i&1 else '.' for i,a in enumerate(L))
                    good={B for B in sq if all(x=='.' or x==y for x,y in zip(s,B))}
                    self.assertEqual(set(solve(s,float('inf'))[0]),good)
                    if len(good)==1 and all(len(solve(s[:i]+'.'+s[i+1:])[0])>=2 for i,x in enumerate(s) if x!='.'):
                        maximum=max(maximum,mask.bit_count())
            self.assertEqual(maximum,k)
    def test_all_boolean_models_n2(self):
        L='0110';n=2;C=list(clauses(n,'....',L))
        models=[]
        for m in range(1<<8):
            b={i+1 for i in range(8) if m>>i&1}
            if sat(C[:-1],b):models.append(b)
        self.assertCountEqual(models,[model('1001',2),model(L,2)])
        self.assertEqual([b for b in models if sat(C,b)],[model('1001',2)])
    def test_all_cell_assignments_n3(self):
        sq=set(all_latin(3));L=min(sq)
        cnf3=list(clauses(3,'.'*9,L))
        for a in itertools.product('012',repeat=9):
            b=''.join(a)
            self.assertEqual(sat(cnf3,model(b,3)),b in sq and b!=L)
    def test_models_against_every_clause(self):
        self.assertEqual([c for c in F if not sat([c],model(w['latin'],9))],[F[-1]])
        for t,B in zip(w['clues'],w['alternatives']):
            r,c,z=t;expected=1+81*r+9*c+z
            b=model(B,9)
            self.assertEqual([cl for cl in F if not sat([cl],b)],[(expected,)])
    def test_noncritical(self):
        with self.assertRaises(ValueError):certify('.'*9)
        with self.assertRaises(ValueError):certify('0110')
        with self.assertRaises(ValueError):solve('00..')
        with self.assertRaises(ValueError):solve('02..')
        with self.assertRaises(ValueError):solve('123')
        with self.assertRaisesRegex(ValueError,'SAT:'):Prover(list(clauses(2,'....','0110'))).derive()
        with self.assertRaisesRegex(ValueError,'SAT:'):Prover(F[:-1]).derive()
        # The full set with its first unit omitted must have a model.
        with self.assertRaisesRegex(ValueError,'SAT:'):Prover(F[:-49]+F[-48:]).derive()
    def test_bad_witnesses(self):
        def reject(f):
            v0=deepcopy(w);f(v0)
            with self.assertRaises(ValueError):v.validate(v0)
        reject(lambda a:a.update(n=8))
        reject(lambda a:a.update(grid='9'+a['grid'][1:]))
        reject(lambda a:a.update(latin=a['latin'][:-1]))
        reject(lambda a:a.update(latin='0'+a['latin'][1:]))
        reject(lambda a:a['alternatives'].pop())
        reject(lambda a:a['alternatives'].__setitem__(0,w['latin']))
        reject(lambda a:a['alternatives'].__setitem__(0,w['alternatives'][1]))
        reject(lambda a:a['clues'].__setitem__(0,w['clues'][2]))
        reject(lambda a:a['clues'][0].__setitem__(2,True))
        reject(lambda a:a['alternatives'].__setitem__(1,'0'*81))
    def test_bad_formula(self):
        lines=cnf.splitlines()
        for i,repl in [(0,'p cnf 729 9039'),(1,lines[2]),(2,'-1 -3 0'),(-1,'1 0'),(-2,'2 0'),(3,'-1 -730 0')]:
            t=lines.copy();t[i]=repl
            with self.assertRaises(ValueError):v.check_formula('\n'.join(t),w)
        with self.assertRaises(ValueError):v.check_formula('\n'.join(lines[:-1]),w)
    def test_bad_proof(self):
        lines=lr.splitlines()
        for alt in ('','\n'.join(lines[:-1]),lr+lr,lr.replace('9041 ','2041 ',1),lr.replace(' 0 ',' 0 999999 ',1),'9041 0 1 0\n'):
            with self.assertRaises(ValueError):v.check_proof(F,alt,dr,729)
        with self.assertRaises(ValueError):v.check_proof(F,lr,'0\n',729)
        with self.assertRaises(ValueError):v.check_proof(F[:-1]+[(1,)],lr,dr,729)
if __name__=='__main__':unittest.main(verbosity=2)
