from collections import Counter
import subprocess
from pathlib import Path
for line in Path('stage/unswap.out').read_text().splitlines():
    if not line.startswith('HIT'):continue
    pack=line.split()[2:-1]
    d=''.join(max(map(str,range(9)),key=lambda i:sum(a[p]==i for a in pack)+(i!='8')) for p in range(3))
    if d not in pack:continue
    pack.remove(d)
    for name in ['contract8','unswap8']:
        out=subprocess.check_output(['build/'+name],input=' '.join(pack),text=True)
        for t in out.splitlines():
            if t.startswith('HIT'):
                print(name,d,line,t,sep=' | ')
