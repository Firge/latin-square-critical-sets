"""Finite local batches, no network. Resume the last complete first-matching index."""
import argparse,concurrent.futures,datetime,os,subprocess
from pathlib import Path
p=argparse.ArgumentParser()
p.add_argument('folder',type=Path)
p.add_argument('cases',nargs='*')
p.add_argument('-j',type=int,default=2)
args=p.parse_args()
if not 1<=args.j<=min(8,os.cpu_count() or 1):p.error('invalid worker count')
names=subprocess.check_output(['build/regular','list'],text=True).split()+['B','C']
selected=args.cases or names
if len(set(selected))!=len(selected) or not set(selected)<=set(names):p.error('invalid cases')
args.folder.mkdir(parents=True,exist_ok=True)
def stamp():return datetime.datetime.now(datetime.timezone.utc).isoformat()
def work(name):
    f=args.folder/(name+'.log')
    next_index=0
    if f.exists():
        for line in f.read_text().splitlines():
            a=line.split()
            if len(a)==11 and a[:2]==['CHECKPOINT',name]:next_index=max(next_index,int(a[2]))
            if len(a)==12 and a[:2]==['END',name]:return
    cmd=['build/regular',name,str(next_index)]
    print(stamp(),'start',cmd,flush=True)
    with f.open('a') as out:
        print('#',stamp(),' '.join(cmd),file=out,flush=True)
        subprocess.run(cmd,check=True,stdout=out)
    print(stamp(),'finished',name,flush=True)
with concurrent.futures.ThreadPoolExecutor(args.j) as pool:list(pool.map(work,selected))
