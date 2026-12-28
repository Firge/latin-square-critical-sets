"""Enumerate all alternatives after each single deletion and select a shortest trade."""
from pathlib import Path
import json,csv,sys
from pilot import solve

def generate(folder):
    w=json.loads((folder/'witness.json').read_text())
    s=w['grid'];L=w['latin'];n=w['n']
    total=0;worst=0
    table=[]
    for j,(r,c,z) in enumerate(w['clues']):
        i=n*r+c
        sol,nodes=solve(s[:i]+'.'+s[i+1:],limit=float('inf'))
        if sol.count(L)!=1 or len(set(sol))!=len(sol) or len(sol)<2:
            raise ValueError('bad enumeration')
        alt=[v for v in sol if v!=L]
        def size(v):return sum(a!=b for a,b in zip(v,L))
        selected=min(alt,key=lambda v:(size(v),v))
        w['alternatives'][j]=selected
        total+=len(alt)
        worst=max(worst,len(alt))
        table.append((r,c,z,len(alt),size(selected),selected))
    with (folder/'deletions.csv').open('w',newline='') as f:
        writer=csv.writer(f,lineterminator='\n')
        writer.writerow(['row','column','symbol','alternatives_excluding_L','min_changed_cells','alternative'])
        writer.writerows(table)
    (folder/'witness.json').write_text(json.dumps(w,indent=2)+'\n')
    print(folder, 'total alternatives',total,'max per deletion',worst, 'max shortest trade',max(r[4] for r in table))
if __name__=='__main__':
    for s in sys.argv[1:]:generate(Path(s))
