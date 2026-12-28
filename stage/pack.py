"""Create a self-contained offline verification archive in the worktree root."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from hashlib import sha256
files=[Path('Makefile'),Path('data/hit48.txt'),Path('results/hit48/witness.json')]
files += [Path('results/hit48')/f for f in ('alternative.cnf','unique.drat','unique.lrat')]
files+=list(Path('third_party/drat-trim').glob('*'))
files+=[p for p in Path('stage').rglob('*') if p.is_file() and '__pycache__' not in p.parts and p.suffix!='.log']
name=Path('critical-sets-local.zip')
with ZipFile(name,'w',compression=ZIP_DEFLATED) as z:
    for p in sorted(files):z.write(p)
print(sha256(name.read_bytes()).hexdigest(),name)
