"""Extract and rebase just the order-9 data from R. Bean's A063437 file."""
import hashlib
from pathlib import Path
from pilot import solve
p=Path('external/a063437_5.txt').read_bytes()
if hashlib.sha256(p).hexdigest()!='f116702018c36ca77446c663ab4e41d079e59966d16a4cee0d31e5e94e5cfa45':
    raise ValueError('revision mismatch')
a=p.decode().splitlines()
trans=str.maketrans('123456789','012345678')
s=''.join(a[3:12]).translate(trans)
L=''.join(a[1].split('latin: ')[1].split()).translate(trans)
if solve(s)[0]!=[L]:raise ValueError('wrong completion')
Path('data/bean47.txt').write_text(''.join(s[i:i+9]+'\n' for i in range(0,81,9)))
