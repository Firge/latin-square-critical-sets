"""Finite construction from the original aligned packing. Each rewrite is atomic."""
from pathlib import Path
import subprocess
def relabel(pack,labels,order=(0,1,2)):
    return {''.join(labels[int(t[p])] for p in order) for t in pack}
def exchange(pack,a,b):
    pack.remove(a);pack.remove(b)
    pack.update((b[0]+a[1:],a[0]+b[1:]))
def split(pack,label,a,b,c):
    for p,t in enumerate((a,b,c)):
        pack.remove(t)
        pack.add(t[:p]+label+t[p+1:])
    pack.add(a[0]+b[1]+c[2])
def check(pack,k,m):
    assert pack==set(Path(f'stage/{k}.pack').read_text().split())
    grid=subprocess.check_output([f'build/replay{m}'],input=' '.join(sorted(pack)),text=True)
    file='data/hit48.txt' if k==48 else f'stage/{k}.txt'
    assert grid.split()==Path(file).read_text().split()
    print(k,' '.join(sorted(pack)))
P=set(Path('stage/48.pack').read_text().split())
check(P,48,8)
P=relabel(P,'35204617',(0,2,1))
exchange(P,'074','651')
P=relabel(P,'02345678')
split(P,'1','804','428','853')
exchange(P,'547','230')
P.add('748')
check(P,'bridge62',9)
P=relabel(P,'013456789')
split(P,'2','896','519','105')
exchange(P,'358','789')
check(P,79,10)
