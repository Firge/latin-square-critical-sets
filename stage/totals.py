"""Aggregate completed overlap classes only. Use with the raw search logs."""
from pathlib import Path
import sys
files=[Path(p) for p in sys.argv[1:]]
rows=[line.split() for file in files for line in file.read_text().splitlines() if line.startswith('END ')]
assert {r[1] for r in rows}=={'000','100','110','111'}
print(*[sum(int(r[i]) for r in rows) for i in range(3,8)])
